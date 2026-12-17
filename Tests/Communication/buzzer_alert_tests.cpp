#include "3_Module/Buzzer/buzzer_alert_controller.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>

#define CHECK(condition) \
    do { if (!(condition)) { \
        std::fprintf(stderr, "line %d: %s\n", __LINE__, #condition); \
        std::exit(1); \
    } } while (0)

static buzzer::Input Disabled(chassis::StopReason reason = chassis::StopReason::Startup)
{
    buzzer::Input input{};
    input.state = chassis::State::Disabled;
    input.stop_reason = reason;
    return input;
}

static buzzer::Input Active(bool ready = false)
{
    buzzer::Input input{};
    input.state = chassis::State::Controlling;
    input.stop_reason = chassis::StopReason::Startup;
    input.ready = ready;
    input.remote_valid = true;
    input.switch_on = true;
    input.neutral = true;
    return input;
}

static buzzer::Input SafeOff()
{
    buzzer::Input input = Disabled(chassis::StopReason::DmFault);
    input.remote_valid = true;
    input.switch_off = true;
    input.neutral = true;
    return input;
}

static void TestStartupAndNormalOffAreSilent()
{
    buzzer::AlertController controller;
    auto input = Disabled(chassis::StopReason::RemoteOffline);
    input.now_ms = 0;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input = Disabled(chassis::StopReason::InvalidChannels);
    input.now_ms = 1;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input = Disabled(chassis::StopReason::SwitchOff);
    input.now_ms = 2;
    input.remote_valid = true;
    input.switch_off = true;
    input.neutral = true;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
}

static void TestReadyMelodyTimingAndRetrigger()
{
    buzzer::AlertController controller;
    auto input = Active(true);
    input.now_ms = 0;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC6);

    input.now_ms = 69;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC6);
    input.now_ms = 70;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 74;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 75;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyE6);
    input.now_ms = 144;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyE6);
    input.now_ms = 145;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 149;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 150;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyG6);
    input.now_ms = 219;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyG6);
    input.now_ms = 220;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 224;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 225;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC7);
    input.now_ms = 404;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC7);
    input.now_ms = 405;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input.ready = false;
    input.state = chassis::State::Acquiring;
    input.now_ms = 500;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.ready = true;
    input.state = chassis::State::Controlling;
    input.now_ms = 501;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC6);
}

static void TestFaultPreemptsMelodyAndRepeats()
{
    buzzer::AlertController controller;
    auto input = Active(true);
    input.now_ms = 100;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC6);

    input = Disabled(chassis::StopReason::DmFault);
    input.now_ms = 150;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
    input.now_ms = 1149;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
    input.now_ms = 1150;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 5149;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 5150;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
}

static void TestSafeOffAcknowledgesAndOnRetries()
{
    buzzer::AlertController controller;
    auto input = Active();
    input.now_ms = 0;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input = Disabled(chassis::StopReason::CanTxFault);
    input.now_ms = 1;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);

    input = SafeOff();
    input.now_ms = 100;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
    input.now_ms = 299;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
    input.now_ms = 300;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
    input.now_ms = 5000;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input = Disabled(chassis::StopReason::CanTxFault);
    input.remote_valid = true;
    input.switch_on = true;
    input.now_ms = 5001;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
}

static void TestRemoteLossAfterSessionAndRecovery()
{
    buzzer::AlertController controller;
    auto input = Active();
    input.now_ms = 0;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input = Disabled(chassis::StopReason::RemoteOffline);
    input.now_ms = 1;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);

    input = Active(true);
    input.now_ms = 2;
    CHECK(controller.Update(input) == buzzer::Tone::ReadyC6);
}

static void TestTimeWrap()
{
    buzzer::AlertController controller;
    auto input = Active();
    input.now_ms = std::numeric_limits<uint32_t>::max() - 10U;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);

    input = Disabled(chassis::StopReason::TimingOverrun);
    input.now_ms = std::numeric_limits<uint32_t>::max() - 5U;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
    input.now_ms = 993U;
    CHECK(controller.Update(input) == buzzer::Tone::Fault);
    input.now_ms = 994U;
    CHECK(controller.Update(input) == buzzer::Tone::Silent);
}

int main()
{
    TestStartupAndNormalOffAreSilent();
    TestReadyMelodyTimingAndRetrigger();
    TestFaultPreemptsMelodyAndRepeats();
    TestSafeOffAcknowledgesAndOnRetries();
    TestRemoteLossAfterSessionAndRecovery();
    TestTimeWrap();
    std::puts("Buzzer alert controller tests passed.");
}
