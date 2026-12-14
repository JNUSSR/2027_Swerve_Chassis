#include "xcp_rtiostream.h"

#include "4_Task/ExternalMode/xcp_byte_queue.h"
#include "4_Task/ExternalMode/xcp_uart_adapter.h"
#include "main.h"
#include "usart.h"

#include <atomic>
#include <cstdint>
#include <cstring>

namespace
{
constexpr int kStreamId = 10;
constexpr size_t kRxQueueCapacity = 4096U;

#if defined(__arm__) && !defined(XCP_PLATFORM_HOST_TEST)
#define XCP_UART_D1_BSS __attribute__((section(".bss.ram_d1_bss")))
#else
#define XCP_UART_D1_BSS
#endif

XCP_UART_D1_BSS
XcpByteQueue<kRxQueueCapacity> rxQueue;
XCP_UART_D1_BSS
XcpByteQueue<XCP_UART_TX_QUEUE_CAPACITY> txQueue;
alignas(32) __attribute__((section(".ram_d2")))
uint8_t txDmaBuffer[XCP_UART_TX_DMA_CHUNK_SIZE];
std::atomic<bool> streamOpen{false};
std::atomic<bool> uartOwned{false};
std::atomic<bool> txDmaActive{false};
std::atomic<bool> uartFault{false};
std::atomic<bool> rxOverflow{false};
std::atomic<uint32_t> txSendCalls{0U};
std::atomic<uint32_t> txSentBytes{0U};
std::atomic<uint32_t> rxIncompletePolls{0U};

void EnableCycleCounter()
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void Uart10ReceiveCallback(uint8_t *data, uint16_t length)
{
    if (!rxQueue.Push(data, length))
    {
        rxOverflow.store(true, std::memory_order_release);
    }
}

void TryStartTxDma()
{
    for (;;)
    {
        if (!streamOpen.load(std::memory_order_acquire) ||
            uartFault.load(std::memory_order_acquire))
        {
            return;
        }

        bool expected = false;
        if (!txDmaActive.compare_exchange_strong(
                expected, true, std::memory_order_acq_rel))
        {
            return;
        }

        const size_t count = txQueue.Pop(txDmaBuffer, sizeof(txDmaBuffer));
        if (count == 0U)
        {
            txDmaActive.store(false, std::memory_order_release);
            if (txQueue.Available() == XCP_UART_TX_QUEUE_CAPACITY)
            {
                return;
            }
            continue;
        }

        if (HAL_UART_Transmit_DMA(&huart10, txDmaBuffer,
                                  static_cast<uint16_t>(count)) != HAL_OK)
        {
            txDmaActive.store(false, std::memory_order_release);
            uartFault.store(true, std::memory_order_release);
        }
        return;
    }
}

void RecoverUartInTaskContext()
{
    if (!uartFault.exchange(false, std::memory_order_acq_rel) ||
        !streamOpen.load(std::memory_order_acquire))
    {
        return;
    }

    HAL_NVIC_DisableIRQ(USART10_IRQn);
    HAL_NVIC_DisableIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_DisableIRQ(DMA2_Stream2_IRQn);
    (void)HAL_UART_AbortTransmit(&huart10);
    (void)HAL_UART_AbortReceive(&huart10);
    txDmaActive.store(false, std::memory_order_release);
    txQueue.Clear();
    rxQueue.Clear();
    rxOverflow.store(false, std::memory_order_release);
    UART_SetExternalOwnership(&huart10, true);
    const HAL_StatusTypeDef status = UART_Init(&huart10, Uart10ReceiveCallback);
    HAL_NVIC_ClearPendingIRQ(USART10_IRQn);
    HAL_NVIC_ClearPendingIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_ClearPendingIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_EnableIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_EnableIRQ(USART10_IRQn);
    if (status != HAL_OK)
    {
        uartFault.store(true, std::memory_order_release);
    }
}
}

extern "C" int rtIOStreamOpen(int argc, void *argv[])
{
    (void)argc;
    (void)argv;

    bool expected = false;
    if (!streamOpen.compare_exchange_strong(expected, true, std::memory_order_acq_rel))
    {
        return RTIOSTREAM_ERROR;
    }

    HAL_NVIC_DisableIRQ(USART10_IRQn);
    HAL_NVIC_DisableIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_DisableIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_SetPriority(USART10_IRQn, 7U, 0U);
    HAL_NVIC_SetPriority(DMA2_Stream1_IRQn, 7U, 0U);
    HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 7U, 0U);
    rxQueue.Clear();
    txQueue.Clear();
    uartFault.store(false, std::memory_order_release);
    rxOverflow.store(false, std::memory_order_release);
    txDmaActive.store(false, std::memory_order_release);
    txSendCalls.store(0U, std::memory_order_release);
    txSentBytes.store(0U, std::memory_order_release);
    EnableCycleCounter();

    UART_SetExternalOwnership(&huart10, true);
    UART_SetErrorCallback(&huart10, XcpUart10_NotifyErrorFromIsr);
    uartOwned.store(true, std::memory_order_release);
    if (UART_Init(&huart10, Uart10ReceiveCallback) != HAL_OK)
    {
        streamOpen.store(false, std::memory_order_release);
        uartOwned.store(false, std::memory_order_release);
        UART_SetErrorCallback(&huart10, nullptr);
        UART_SetExternalOwnership(&huart10, false);
        HAL_NVIC_EnableIRQ(DMA2_Stream1_IRQn);
        HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
        HAL_NVIC_EnableIRQ(USART10_IRQn);
        return RTIOSTREAM_ERROR;
    }

    HAL_NVIC_EnableIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_EnableIRQ(USART10_IRQn);
    return kStreamId;
}

extern "C" int rtIOStreamSend(int streamID, const void *src,
                               size_t size, size_t *sizeSent)
{
    if (sizeSent != nullptr)
    {
        *sizeSent = 0U;
    }
    if (streamID != kStreamId || !streamOpen.load(std::memory_order_acquire) ||
        src == nullptr || sizeSent == nullptr || size == 0U)
    {
        return RTIOSTREAM_ERROR;
    }
    RecoverUartInTaskContext();
    if (uartFault.load(std::memory_order_acquire))
    {
        return RTIOSTREAM_ERROR;
    }

    const auto *bytes = static_cast<const uint8_t *>(src);
    if (size <= XCP_UART_TX_QUEUE_CAPACITY)
    {
        if (!txQueue.PushExact(bytes, size))
        {
            return RTIOSTREAM_NO_ERROR;
        }
        *sizeSent = size;
    }
    else
    {
        *sizeSent = txQueue.PushSome(bytes, size);
        if (*sizeSent == 0U)
        {
            return RTIOSTREAM_NO_ERROR;
        }
    }

    txSendCalls.fetch_add(1U, std::memory_order_relaxed);
    txSentBytes.fetch_add(static_cast<uint32_t>(*sizeSent), std::memory_order_relaxed);
    TryStartTxDma();
    return uartFault.load(std::memory_order_acquire)
        ? RTIOSTREAM_ERROR : RTIOSTREAM_NO_ERROR;
}

extern "C" int rtIOStreamRecv(int streamID, void *dst,
                               size_t size, size_t *sizeRecvd)
{
    if (sizeRecvd != nullptr)
    {
        *sizeRecvd = 0U;
    }
    if (streamID != kStreamId || !streamOpen.load(std::memory_order_acquire) ||
        dst == nullptr || sizeRecvd == nullptr || size == 0U)
    {
        return RTIOSTREAM_ERROR;
    }
    RecoverUartInTaskContext();
    if (uartFault.load(std::memory_order_acquire) ||
        rxOverflow.load(std::memory_order_acquire))
    {
        return RTIOSTREAM_ERROR;
    }

    *sizeRecvd = rxQueue.PopExact(static_cast<uint8_t *>(dst), size);
    if (*sizeRecvd == 0U)
    {
        rxIncompletePolls.fetch_add(1U, std::memory_order_relaxed);
    }
    return RTIOSTREAM_NO_ERROR;
}

extern "C" int rtIOStreamClose(int streamID)
{
    if (streamID != kStreamId)
    {
        return RTIOSTREAM_ERROR;
    }
    if (!streamOpen.exchange(false, std::memory_order_acq_rel))
    {
        return RTIOSTREAM_NO_ERROR;
    }

    HAL_NVIC_DisableIRQ(USART10_IRQn);
    HAL_NVIC_DisableIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_DisableIRQ(DMA2_Stream2_IRQn);
    const HAL_StatusTypeDef txStatus = HAL_UART_AbortTransmit(&huart10);
    const HAL_StatusTypeDef rxStatus = HAL_UART_AbortReceive(&huart10);
    txDmaActive.store(false, std::memory_order_release);
    txQueue.Clear();
    rxQueue.Clear();
    rxOverflow.store(false, std::memory_order_release);
    uartFault.store(false, std::memory_order_release);
    UART_SetErrorCallback(&huart10, nullptr);
    UART_SetExternalOwnership(&huart10, false);
    uartOwned.store(false, std::memory_order_release);
    HAL_NVIC_ClearPendingIRQ(USART10_IRQn);
    HAL_NVIC_ClearPendingIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_ClearPendingIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_EnableIRQ(DMA2_Stream1_IRQn);
    HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_EnableIRQ(USART10_IRQn);
    return txStatus == HAL_OK && rxStatus == HAL_OK
        ? RTIOSTREAM_NO_ERROR : RTIOSTREAM_ERROR;
}

extern "C" void XcpUart10_NotifyErrorFromIsr(void)
{
    uartFault.store(true, std::memory_order_release);
}

extern "C" void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart != &huart10 || !uartOwned.load(std::memory_order_acquire) ||
        !streamOpen.load(std::memory_order_acquire))
    {
        return;
    }
    txDmaActive.store(false, std::memory_order_release);
    TryStartTxDma();
}

extern "C" void XcpUart10_GetAndResetTxStats(uint32_t *sendCalls,
                                               uint32_t *sentBytes,
                                               uint32_t *blockedCycles)
{
    if (sendCalls != nullptr)
    {
        *sendCalls = txSendCalls.exchange(0U, std::memory_order_acq_rel);
    }
    if (sentBytes != nullptr)
    {
        *sentBytes = txSentBytes.exchange(0U, std::memory_order_acq_rel);
    }
    if (blockedCycles != nullptr)
    {
        *blockedCycles = 0U;
    }
}

extern "C" void XcpUart10_GetAndResetRxStats(uint32_t *incompletePolls)
{
    if (incompletePolls != nullptr)
    {
        *incompletePolls = rxIncompletePolls.exchange(0U, std::memory_order_acq_rel);
    }
}
