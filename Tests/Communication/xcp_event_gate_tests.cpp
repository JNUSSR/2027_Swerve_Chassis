#include "4_Task/ExternalMode/xcp_event_gate.h"

#include <atomic>
#include <cassert>
#include <cstdio>
#include <thread>
#include <vector>

int main()
{
    xcp::EventGate gate;
    assert(!gate.TryEnter());
    assert(gate.Open());

    constexpr unsigned workerCount = 8U;
    constexpr unsigned iterations = 50000U;
    std::atomic<unsigned> completed{0U};
    std::vector<std::thread> workers;
    workers.reserve(workerCount);
    for (unsigned worker = 0; worker < workerCount; ++worker)
    {
        workers.emplace_back([&]() {
            for (unsigned i = 0; i < iterations; ++i)
            {
                if (!gate.TryEnter()) continue;
                completed.fetch_add(1U, std::memory_order_relaxed);
                gate.Leave();
            }
        });
    }

    while (completed.load(std::memory_order_relaxed) == 0U)
        std::this_thread::yield();
    gate.Close();
    for (auto &worker : workers) worker.join();
    assert(gate.InFlightCount() == 0U);
    assert(!gate.TryEnter());
    assert(gate.Open());
    assert(gate.TryEnter());
    gate.Close();
    assert(gate.InFlightCount() == 1U);
    gate.Leave();
    assert(gate.InFlightCount() == 0U);
    assert(gate.Open());
    assert(completed.load(std::memory_order_relaxed) > 0U);
    std::puts("XCP event gate tests passed.");
}
