#include "Uart_Task.h"

#include "2_Device/Remote/IBus/ibus_uart.h"
#include "cmsis_os2.h"
#include "main.h"
#if defined(ENABLE_XCP) && !ENABLE_XCP
#include "4_Task/ChassisTask/ChassisTask.h"
#include "usart.h"

#include <cmath>
#include <cstdint>
#include <cstring>

namespace
{
constexpr float kRadiansToDegrees = 57.29577951308232f;
alignas(32) __attribute__((section(".ram_d2")))
uint8_t odometryVofaDmaFrame[64];

bool SendLocalOdometryVofa()
{
    ChassisLocalOdometrySnapshot snapshot{};
    if (!Chassis_ReadLocalOdometry(&snapshot) ||
        huart10.gState != HAL_UART_STATE_READY)
        return false;

    const auto &odom = snapshot.odometry;
    const float channels[15] = {
        static_cast<float>(odom.x_m),
        static_cast<float>(odom.y_m),
        static_cast<float>(odom.yaw_unwrapped_rad) * kRadiansToDegrees,
        odom.vx_base_m_s,
        odom.vy_base_m_s,
        odom.yaw_rate_rad_s,
        odom.wheel_yaw_rate_rad_s,
        odom.residual_m_s[0],
        odom.residual_m_s[1],
        odom.residual_m_s[2],
        odom.residual_m_s[3],
        static_cast<float>(odom.quality),
        static_cast<float>(odom.slip_count),
        static_cast<float>(odom.reset_count),
        static_cast<float>(g_chassis_debug.stop_reason)
    };
    for (unsigned i = 0; i < 15U; ++i)
        if (!std::isfinite(channels[i])) return false;

    std::memcpy(odometryVofaDmaFrame, channels, sizeof(channels));
    odometryVofaDmaFrame[60] = 0x00U;
    odometryVofaDmaFrame[61] = 0x00U;
    odometryVofaDmaFrame[62] = 0x80U;
    odometryVofaDmaFrame[63] = 0x7FU;
    return HAL_UART_Transmit_DMA(&huart10, odometryVofaDmaFrame,
                                 static_cast<uint16_t>(sizeof(odometryVofaDmaFrame))) == HAL_OK;
}
}
#endif

void UartTask()
{
    IBus_Uart_Init();
    for (;;)
    {
        IBus_Uart_Poll();
#if defined(ENABLE_XCP) && !ENABLE_XCP
        (void)SendLocalOdometryVofa();
#endif
        osDelay(10U);
    }
}
