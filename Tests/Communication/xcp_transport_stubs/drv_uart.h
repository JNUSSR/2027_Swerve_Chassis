#ifndef XCP_TRANSPORT_TEST_DRV_UART_H
#define XCP_TRANSPORT_TEST_DRV_UART_H
#include "usart.h"
typedef void (*UART_Callback)(uint8_t *, uint16_t);
typedef void (*UART_Error_Callback)();
HAL_StatusTypeDef UART_Init(
    UART_HandleTypeDef *uart, UART_Callback callback, UART_Error_Callback error = nullptr);
void UART_SetErrorCallback(UART_HandleTypeDef *uart, UART_Error_Callback callback);
void UART_SetExternalOwnership(UART_HandleTypeDef *uart, bool owned);
#endif
