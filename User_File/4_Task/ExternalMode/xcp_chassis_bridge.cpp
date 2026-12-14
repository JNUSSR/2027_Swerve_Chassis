#include "xcp_chassis_bridge.h"

#include "4_Task/ChassisTask/ChassisTask.h"
#include "cmsis_os2.h"
#include "ext_mode.h"
#include "4_Task/ExternalMode/xcp_event_gate.h"
#include "4_Task/ExternalMode/xcp_rtiostream.h"

#include <atomic>
#include <cstdint>

static_assert(XCP_EXTMODE_EVENT_DECIMATION > 0U,
              "XCP_EXTMODE_EVENT_DECIMATION must be positive");

namespace
{
xcp::EventGate eventGate;
std::atomic<SwerveController *> model{nullptr};
std::atomic<bool> started{false};
osThreadId_t backgroundTask = nullptr;
uint32_t eventDecimationCounter = 0U;

uint32_t ElapsedMicroseconds(uint32_t start, uint32_t end)
{
    const uint32_t cycles = end - start;
    return SystemCoreClock == 0U ? 0U :
        static_cast<uint32_t>((static_cast<uint64_t>(cycles) * 1000000ULL) / SystemCoreClock);
}

void UpdateMaximum(volatile uint32_t &destination, uint32_t value)
{
    if (value > destination) destination = value;
}

void WaitForEventsToDrain()
{
    while (eventGate.InFlightCount() != 0U) osDelay(1U);
}

void RecoverExternalMode()
{
    eventGate.Close();
    g_chassis_debug.xcp_ready = 0U;
    WaitForEventsToDrain();
    (void)extmodeReset();
    (void)rtIOStreamClose(10);
    ++g_chassis_debug.xcp_recovery_count;
}

void XcpBackground(void *)
{
    const extmodeErrorCode_T parseResult = extmodeParseArgs(0, nullptr);
    if (parseResult != EXTMODE_SUCCESS)
    {
        ++g_chassis_debug.xcp_recovery_count;
        osDelay(100U);
    }

    for (;;)
    {
        SwerveController *activeModel = model.load(std::memory_order_acquire);
        if (activeModel == nullptr)
        {
            osDelay(1U);
            continue;
        }

        activeModel->getRTM()->Timing.tFinal = EXTMODE_SIMULATION_RUN_FOREVER;
        const extmodeErrorCode_T initResult = extmodeInit(
            activeModel->getRTM()->extModeInfo,
            &activeModel->getRTM()->Timing.tFinal);
        if (initResult != EXTMODE_SUCCESS)
        {
            RecoverExternalMode();
            osDelay(100U);
            continue;
        }

        g_chassis_debug.xcp_ready = eventGate.Open() ? 1U : 0U;
        if (g_chassis_debug.xcp_ready == 0U)
        {
            RecoverExternalMode();
            osDelay(100U);
            continue;
        }

        bool recover = false;
        while (!recover)
        {
            const extmodeErrorCode_T result = extmodeBackgroundRun();
            if (result != EXTMODE_SUCCESS && result != EXTMODE_EMPTY)
            {
                RecoverExternalMode();
                recover = true;
            }
            else
            {
                osDelay(1U);
            }
        }
        osDelay(50U);
    }
}
} // namespace

void XcpChassisBridge_Start(SwerveController &controller)
{
    bool expected = false;
    if (!started.compare_exchange_strong(expected, true, std::memory_order_acq_rel))
        return;

    model.store(&controller, std::memory_order_release);
    const osThreadAttr_t attributes = {
        .name = "XcpBackground",
        .stack_size = 4096U,
        .priority = osPriorityNormal
    };
    backgroundTask = osThreadNew(XcpBackground, nullptr, &attributes);
    if (backgroundTask == nullptr)
    {
        started.store(false, std::memory_order_release);
        g_chassis_debug.xcp_ready = 0U;
    }
}

void XcpChassisBridge_OnStep(double simulationTime)
{
    if (++eventDecimationCounter < XCP_EXTMODE_EVENT_DECIMATION) return;
    eventDecimationCounter = 0U;
    if (!eventGate.TryEnter()) return;

    const uint32_t start = DWT->CYCCNT;
    const extmodeErrorCode_T result = extmodeEvent(
        0U, static_cast<extmodeSimulationTime_T>(simulationTime));
    UpdateMaximum(g_chassis_debug.extmode_event_max_us,
                  ElapsedMicroseconds(start, DWT->CYCCNT));
    if (result != EXTMODE_SUCCESS) ++g_chassis_debug.extmode_event_errors;
    eventGate.Leave();
}
