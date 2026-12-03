#include "4_Task/ExternalMode/xcp_rtiostream.h"
#include "4_Task/ExternalMode/xcp_uart_adapter.h"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

CoreDebug_Type testCoreDebug{};
DWT_Type testDwt{};
UART_HandleTypeDef huart10{USART10};
extern "C" void HAL_UART_TxCpltCallback(UART_HandleTypeDef *);

namespace
{
XcpUartReceiveCallback rxCallback = nullptr;
XcpUartErrorCallback errorCallback = nullptr;
bool externalOwner = false;
bool failDmaStart = false;
uint32_t txAbortCount = 0U;
uint32_t rxAbortCount = 0U;
uint32_t uartInitCount = 0U;
uint8_t currentDma[512]{};
uint16_t currentDmaLength = 0U;
std::vector<uint8_t> wire;

void CompleteDma()
{
    assert(currentDmaLength != 0U);
    wire.insert(wire.end(), currentDma, currentDma + currentDmaLength);
    currentDmaLength = 0U;
    HAL_UART_TxCpltCallback(&huart10);
}

void DrainDma()
{
    while (currentDmaLength != 0U)
    {
        CompleteDma();
    }
}
}

HAL_StatusTypeDef UART_Init(
    UART_HandleTypeDef *, XcpUartReceiveCallback callback, XcpUartErrorCallback)
{
    ++uartInitCount;
    rxCallback = callback;
    return HAL_OK;
}

void UART_SetErrorCallback(UART_HandleTypeDef *, XcpUartErrorCallback callback)
{
    errorCallback = callback;
}

void UART_SetExternalOwnership(UART_HandleTypeDef *, bool owned)
{
    externalOwner = owned;
}

void HAL_NVIC_DisableIRQ(IRQn_Type) {}
void HAL_NVIC_EnableIRQ(IRQn_Type) {}
void HAL_NVIC_SetPriority(IRQn_Type, uint32_t, uint32_t) {}
void HAL_NVIC_ClearPendingIRQ(IRQn_Type) {}

HAL_StatusTypeDef HAL_UART_Transmit_DMA(
    UART_HandleTypeDef *, uint8_t *data, uint16_t length)
{
    if (failDmaStart)
    {
        return HAL_ERROR;
    }
    assert(currentDmaLength == 0U);
    assert(length <= sizeof(currentDma));
    std::memcpy(currentDma, data, length);
    currentDmaLength = length;
    return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_AbortTransmit(UART_HandleTypeDef *)
{
    ++txAbortCount;
    currentDmaLength = 0U;
    return HAL_OK;
}

HAL_StatusTypeDef HAL_UART_AbortReceive(UART_HandleTypeDef *)
{
    ++rxAbortCount;
    return HAL_OK;
}

int main()
{
    assert(rtIOStreamOpen(0, nullptr) == 10);
    assert(externalOwner && errorCallback != nullptr && rxCallback != nullptr);

    std::array<uint8_t, XCP_UART_TX_QUEUE_CAPACITY> frame{};
    for (size_t i = 0; i < frame.size(); ++i)
    {
        frame[i] = static_cast<uint8_t>(i);
    }
    size_t sent = 0U;
    assert(rtIOStreamSend(10, frame.data(), frame.size(), &sent) == RTIOSTREAM_NO_ERROR);
    assert(sent == frame.size() && currentDmaLength == XCP_UART_TX_DMA_CHUNK_SIZE);

    std::array<uint8_t, XCP_UART_TX_QUEUE_CAPACITY - XCP_UART_TX_DMA_CHUNK_SIZE + 1U> rejected{};
    assert(rtIOStreamSend(10, rejected.data(), rejected.size(), &sent) == RTIOSTREAM_NO_ERROR);
    assert(sent == 0U);
    DrainDma();
    assert(wire.size() == frame.size());
    assert(std::equal(wire.begin(), wire.end(), frame.begin()));

    // A block larger than the ring is accepted in bounded pieces as DMA frees space.
    wire.clear();
    std::vector<uint8_t> large(5000U);
    for (size_t i = 0U; i < large.size(); ++i)
    {
        large[i] = static_cast<uint8_t>((i * 7U) & 0xFFU);
    }
    assert(rtIOStreamSend(10, large.data(), large.size(), &sent) == RTIOSTREAM_NO_ERROR);
    assert(sent == XCP_UART_TX_QUEUE_CAPACITY);
    DrainDma();
    assert(rtIOStreamSend(10, large.data() + sent, large.size() - sent, &sent) == RTIOSTREAM_NO_ERROR);
    assert(sent == large.size() - XCP_UART_TX_QUEUE_CAPACITY);
    DrainDma();
    assert(wire == large);

    uint8_t incoming[] = {0x11U, 0x22U, 0x33U, 0x44U};
    rxCallback(incoming, sizeof(incoming));
    uint8_t received[sizeof(incoming)]{};
    size_t receivedSize = 0U;
    assert(rtIOStreamRecv(10, received, sizeof(received), &receivedSize) == RTIOSTREAM_NO_ERROR);
    assert(receivedSize == sizeof(incoming) && std::memcmp(incoming, received, sizeof(incoming)) == 0);

    // A DMA start error is recovered in task context; the same stream can continue.
    wire.clear();
    failDmaStart = true;
    const uint8_t failedPayload[] = {0xAAU, 0xBBU};
    assert(rtIOStreamSend(10, failedPayload, sizeof(failedPayload), &sent) == RTIOSTREAM_ERROR);
    failDmaStart = false;
    assert(rtIOStreamSend(10, failedPayload, sizeof(failedPayload), &sent) == RTIOSTREAM_NO_ERROR);
    assert(sent == sizeof(failedPayload));
    DrainDma();
    assert(wire.size() == sizeof(failedPayload));

    // UART error callback only latches the fault; recovery/abort happens on task API use.
    errorCallback();
    const uint32_t oldInitCount = uartInitCount;
    assert(rtIOStreamRecv(10, received, 1U, &receivedSize) == RTIOSTREAM_NO_ERROR);
    assert(txAbortCount != 0U && rxAbortCount != 0U && uartInitCount == oldInitCount + 1U);
    assert(externalOwner && errorCallback != nullptr);

    assert(rtIOStreamClose(10) == RTIOSTREAM_NO_ERROR);
    assert(!externalOwner && errorCallback == nullptr);
    assert(rtIOStreamSend(10, failedPayload, sizeof(failedPayload), &sent) == RTIOSTREAM_ERROR);
    assert(rtIOStreamOpen(0, nullptr) == 10);
    assert(rtIOStreamClose(10) == RTIOSTREAM_NO_ERROR);

    std::puts("XCP UART DMA transport tests passed");
    return 0;
}
