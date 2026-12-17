#include "buzzer_alert_controller.h"

namespace buzzer
{
namespace
{
bool IsSafeOff(const Input &input)
{
    return input.remote_valid && input.switch_off && input.neutral;
}
}

void AlertController::Reset()
{
    session_established_ = false;
    previous_ready_ = false;
    previous_fault_ = false;
    safe_off_timing_ = false;
    fault_suppressed_ = false;
    melody_active_ = false;
    safe_off_since_ms_ = 0;
    melody_started_ms_ = 0;
    fault_started_ms_ = 0;
    tone_ = Tone::Silent;
}

bool AlertController::IsAbnormal(chassis::StopReason reason)
{
    switch (reason)
    {
    case chassis::StopReason::Startup:
    case chassis::StopReason::SwitchOff:
        return false;
    default:
        return true;
    }
}

Tone AlertController::Update(const Input &input)
{
    if (input.state != chassis::State::Disabled || input.ready ||
        (input.remote_valid && input.switch_on))
    {
        session_established_ = true;
    }

    const bool safe_off = IsSafeOff(input);
    if (safe_off)
    {
        if (!safe_off_timing_)
        {
            safe_off_timing_ = true;
            safe_off_since_ms_ = input.now_ms;
        }
        if (Elapsed(input.now_ms, safe_off_since_ms_) >= kSafeOffDwellMs)
        {
            fault_suppressed_ = true;
            previous_fault_ = false;
            melody_active_ = false;
            tone_ = Tone::Silent;
            if (input.state == chassis::State::Disabled)
                session_established_ = false;
        }
    }
    else
    {
        safe_off_timing_ = false;
    }

    if (fault_suppressed_ && input.switch_on)
        fault_suppressed_ = false;
    if (input.state != chassis::State::Disabled)
        fault_suppressed_ = false;

    const bool abnormal_reason = IsAbnormal(input.stop_reason);
    const bool fault_active = input.state == chassis::State::Disabled &&
        abnormal_reason && session_established_ && !fault_suppressed_;

    if (fault_active && !previous_fault_)
    {
        fault_started_ms_ = input.now_ms;
        tone_ = Tone::Fault;
    }
    previous_fault_ = fault_active;

    if (fault_active)
    {
        melody_active_ = false;
        const uint32_t elapsed = Elapsed(input.now_ms, fault_started_ms_);
        tone_ = (elapsed % kFaultPeriodMs) < kFaultOnMs ? Tone::Fault : Tone::Silent;
        previous_ready_ = input.ready;
        return tone_;
    }

    if (tone_ == Tone::Fault)
        tone_ = Tone::Silent;

    const bool ready_rising = input.ready && !previous_ready_;
    previous_ready_ = input.ready;
    if (ready_rising)
    {
        melody_started_ms_ = input.now_ms;
        melody_active_ = true;
        tone_ = Tone::ReadyC6;
    }

    if (melody_active_)
    {
        const uint32_t elapsed = Elapsed(input.now_ms, melody_started_ms_);
        if (elapsed >= kReadyMelodyMs)
        {
            melody_active_ = false;
            tone_ = Tone::Silent;
        }
        else if (elapsed < kReadyNoteOnMs)
        {
            tone_ = Tone::ReadyC6;
        }
        else if (elapsed < kReadyNoteOnMs + kReadyNoteGapMs)
        {
            tone_ = Tone::Silent;
        }
        else if (elapsed < 2U * kReadyNoteOnMs + kReadyNoteGapMs)
        {
            tone_ = Tone::ReadyE6;
        }
        else if (elapsed < 2U * (kReadyNoteOnMs + kReadyNoteGapMs))
        {
            tone_ = Tone::Silent;
        }
        else if (elapsed < 3U * kReadyNoteOnMs + 2U * kReadyNoteGapMs)
        {
            tone_ = Tone::ReadyG6;
        }
        else if (elapsed < 3U * (kReadyNoteOnMs + kReadyNoteGapMs))
        {
            tone_ = Tone::Silent;
        }
        else
        {
            tone_ = Tone::ReadyC7;
        }
    }

    return tone_;
}
} // namespace buzzer
