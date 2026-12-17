/**
 * @file tsk_config_and_callback.cpp
 * @author 
 * @brief 临时任务调度测试用函数, 后续用来存放个人定义的回调函数以及若干任务
 *        Task_Init在freertos.c的MX_FREERTOS_Init中被调用, 用于初始化回调函数等
 *
 */

/* Includes ------------------------------------------------------------------*/

#include "tsk_config_and_callback.h"

#include "fdcan.h"
#include "spi.h"
#include "adc.h"
#include "1_Middleware/Driver/CAN/drv_can.h"
#include "1_Middleware/Driver/ADC/drv_adc.h"
#include "1_Middleware/Driver/SPI/drv_spi.h"
#include "2_Device/BSP/Power/bsp_power.h"
#include "2_Device/BSP/Buzzer/bsp_buzzer.h"
#include "2_Device/BSP/BMI088/bsp_bmi088.h"
#include "4_Task/ChassisTask/ChassisTask.h"
#include "1_Middleware/Driver/WDG/drv_wdg.h"
#include "1_Middleware/System/Timestamp/sys_timestamp.h"

/* Private macros ------------------------------------------------------------*/

/* Private types -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
// 全局初始化完成标志位
bool init_finished = false;

/* Private function declarations ---------------------------------------------*/

/* Function prototypes -------------------------------------------------------*/

/**
 * @brief 每3600s调用一次
 *
 */
void Task3600s_Callback()
{
    SYS_Timestamp.TIM_3600s_PeriodElapsedCallback();
}

/**
 * @brief 每1s调用一次
 *
 */
void Task1s_Callback()
{
}

void CAN2_Global_Call_Back(FDCAN_RxHeaderTypeDef &Header, uint8_t *Buffer) {
    switch (Header.Identifier) {
        case (0x201):
        case (0x202):
        case (0x203):
        case (0x204):
            Chassis_CAN_Rx_Dispatch(&hfdcan2, Header, Buffer);
            break;
        case (0x005):
        case (0x006):
        case (0x007):
        case (0x008):
            Chassis_CAN_Rx_Dispatch(&hfdcan2, Header, Buffer);
            break;
    }
}

/**
 * @brief 每1ms调用一次
 *
 */
void Task1ms_Callback()
{
    BSP_BMI088.TIM_1ms_Watchdog_Callback();

    Chassis_Task_1ms_Notify();
    
    // 喂狗
    TIM_1ms_IWDG_PeriodElapsedCallback();
}

/**
 * @brief 初始化任务
 *
 */
void Task_Init()
{
    SYS_Timestamp.Init(&htim5);
    HAL_TIM_Base_Start_IT(&htim5);

    CAN_Init(&hfdcan2, CAN2_Global_Call_Back);
    BSP_Buzzer.Init(4000.0f, 0.0f);
    BSP_Buzzer.Silence();

    // 电源相关ADC
    ADC_Init(&hadc1, 1);

    // 打开DC5输出后再初始化BMI088
    BSP_Power.Init(false, false, true);
    SPI_Init(&hspi2, [](uint8_t *tx, uint8_t *rx,
                        uint16_t txLength, uint16_t rxLength)
    {
        BSP_BMI088.SPI_RxCpltCallback(tx, rx, txLength, rxLength);
    });
    // Initialization polls DMA completions before osKernelStart().
    // Priority 4 lets those IRQs run through FreeRTOS critical-section masking;
    // no RTOS API is called until the priorities return to 5.
    HAL_NVIC_SetPriority(DMA2_Stream3_IRQn, 4, 0);
    HAL_NVIC_SetPriority(DMA2_Stream4_IRQn, 4, 0);
    HAL_NVIC_SetPriority(SPI2_IRQn, 4, 0);
    BSP_BMI088.Init();
    HAL_NVIC_SetPriority(DMA2_Stream3_IRQn, 5, 0);
    HAL_NVIC_SetPriority(DMA2_Stream4_IRQn, 5, 0);
    HAL_NVIC_SetPriority(SPI2_IRQn, 5, 0);
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
    BSP_BMI088.Start_VQF_Task();

    // 定时器中断初始化
    HAL_TIM_Base_Start_IT(&htim6);
    HAL_TIM_Base_Start_IT(&htim7);


    // 标记初始化完成
    init_finished = true;
}

/**
 * @brief 前台循环任务
 *
 */
void Task_Loop()
{
}

/**
 * @brief GPIO中断回调函数
 *
 * @param GPIO_Pin 中断引脚
 */
extern "C" void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (!init_finished)
    {
        return;
    }
    BSP_BMI088.EXTI_Flag_Callback(GPIO_Pin);
}

/**
 * @brief 定时器中断回调函数
 *
 * @param htim
 */
extern "C" void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (!init_finished)
    {
        return;
    }

    // 选择回调函数
    if (htim->Instance == TIM5)
    {
        Task3600s_Callback();
    }
    else if (htim->Instance == TIM6)
    {
        Task1s_Callback();
    }
    else if (htim->Instance == TIM7)
    {
        Task1ms_Callback();
    }
}

/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
