#ifndef XCP_TRANSPORT_TEST_HAL_H
#define XCP_TRANSPORT_TEST_HAL_H

#include <cstdint>

enum HAL_StatusTypeDef { HAL_OK, HAL_ERROR, HAL_BUSY, HAL_TIMEOUT };
struct UART_HandleTypeDef { void *Instance; };
struct CoreDebug_Type { uint32_t DEMCR; };
struct DWT_Type { uint32_t CTRL; uint32_t CYCCNT; };

extern CoreDebug_Type testCoreDebug;
extern DWT_Type testDwt;
#define CoreDebug (&testCoreDebug)
#define DWT (&testDwt)
#define CoreDebug_DEMCR_TRCENA_Msk (1U << 24U)
#define DWT_CTRL_CYCCNTENA_Msk 1U

enum IRQn_Type { USART10_IRQn, DMA2_Stream1_IRQn, DMA2_Stream2_IRQn };
void HAL_NVIC_DisableIRQ(IRQn_Type irq);
void HAL_NVIC_EnableIRQ(IRQn_Type irq);
void HAL_NVIC_SetPriority(IRQn_Type irq, uint32_t priority, uint32_t subPriority);
void HAL_NVIC_ClearPendingIRQ(IRQn_Type irq);
HAL_StatusTypeDef HAL_UART_Transmit_DMA(
    UART_HandleTypeDef *uart, uint8_t *data, uint16_t length);
HAL_StatusTypeDef HAL_UART_AbortTransmit(UART_HandleTypeDef *uart);
HAL_StatusTypeDef HAL_UART_AbortReceive(UART_HandleTypeDef *uart);

#endif
