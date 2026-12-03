#ifndef SSR_XCP_UART_ADAPTER_H
#define SSR_XCP_UART_ADAPTER_H

#include "usart.h"

typedef void (*XcpUartReceiveCallback)(uint8_t *data, uint16_t length);
typedef void (*XcpUartErrorCallback)();

HAL_StatusTypeDef UART_Init(UART_HandleTypeDef *uart,
                            XcpUartReceiveCallback callback,
                            XcpUartErrorCallback error = nullptr);
void UART_SetErrorCallback(UART_HandleTypeDef *uart, XcpUartErrorCallback callback);
void UART_SetExternalOwnership(UART_HandleTypeDef *uart, bool owned);

#endif
