#include "pi_velocity_command.h"

#include "stm32h7xx_hal.h"

namespace
{
pi_command::Parser receiver;
}

void PiCommand_Receive(const uint8_t *data, uint16_t length, uint32_t now_ms)
{
    receiver.Feed(data, length, now_ms);
}

pi_command::Snapshot PiCommand_GetSnapshot(uint32_t now_ms)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const auto snapshot = receiver.GetSnapshot(now_ms);
    __set_PRIMASK(mask);
    return snapshot;
}

extern "C" void PiCommand_Receive_C(const uint8_t *data, uint16_t length)
{
    PiCommand_Receive(data, length, HAL_GetTick());
}
