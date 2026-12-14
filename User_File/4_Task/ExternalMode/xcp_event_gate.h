#ifndef SSR_XCP_EVENT_GATE_H
#define SSR_XCP_EVENT_GATE_H

#include <atomic>
#include <cstdint>

namespace xcp
{
class EventGate
{
public:
    static constexpr uint32_t kOpenBit = 0x80000000U;
    static constexpr uint32_t kInFlightMask = ~kOpenBit;

    bool TryEnter()
    {
        uint32_t state = state_.load(std::memory_order_relaxed);
        while ((state & kOpenBit) != 0U)
        {
            if ((state & kInFlightMask) == kInFlightMask) return false;
            if (state_.compare_exchange_weak(
                    state, state + 1U, std::memory_order_acquire,
                    std::memory_order_relaxed))
                return true;
        }
        return false;
    }

    void Leave()
    {
        state_.fetch_sub(1U, std::memory_order_release);
    }

    void Close()
    {
        state_.fetch_and(kInFlightMask, std::memory_order_acq_rel);
    }

    uint32_t InFlightCount() const
    {
        return state_.load(std::memory_order_acquire) & kInFlightMask;
    }

    bool Open()
    {
        uint32_t expected = 0U;
        return state_.compare_exchange_strong(
            expected, kOpenBit, std::memory_order_release,
            std::memory_order_relaxed);
    }

private:
    static_assert(ATOMIC_INT_LOCK_FREE == 2,
                  "The XCP event gate requires lock-free 32-bit atomics");
    std::atomic<uint32_t> state_{0U};
};
} // namespace xcp

#endif
