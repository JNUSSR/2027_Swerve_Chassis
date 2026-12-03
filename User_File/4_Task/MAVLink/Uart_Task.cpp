#include "Uart_Task.h"

#include "2_Device/Remote/IBus/ibus_uart.h"
#include "cmsis_os2.h"
#include "main.h"

void UartTask()
{
    IBus_Uart_Init();
    for (;;)
    {
        IBus_Uart_Poll();
        osDelay(10);
    }
}
