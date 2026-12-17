#ifndef BUZZER_ALERT_CONTROLLER_H
#define BUZZER_ALERT_CONTROLLER_H

#include "3_Module/Chassis/ibus_chassis_control.h"

#include <cstdint>

namespace buzzer
{
enum class Tone : uint8_t
{
    Silent,
    Fault,
    ReadyC6,
    ReadyE6,
    ReadyG6,
    ReadyC7
};

struct Input
{
    uint32_t now_ms = 0;
    chassis::State state = chassis::State::Disabled;
    chassis::StopReason stop_reason = chassis::StopReason::Startup;
    bool ready = false;
    bool remote_valid = false;
    bool switch_on = false;
    bool switch_off = false;
    bool neutral = false;
};

class AlertController
{
public:
    static constexpr uint32_t kSafeOffDwellMs = 200U;
    static constexpr uint32_t kReadyNoteOnMs = 70U;
    static constexpr uint32_t kReadyNoteGapMs = 5U;
    static constexpr uint32_t kReadyFinalNoteMs = 180U;
    static constexpr uint32_t kReadyMelodyMs =
        3U * (kReadyNoteOnMs + kReadyNoteGapMs) + kReadyFinalNoteMs;
    static constexpr uint32_t kFaultOnMs = 1000U;
    static constexpr uint32_t kFaultPeriodMs = 5000U;

    void Reset();
    Tone Update(const Input &input);
    Tone GetTone() const { return tone_; }

private:
    static bool IsAbnormal(chassis::StopReason reason);
    static uint32_t Elapsed(uint32_t now, uint32_t start) { return now - start; }

    bool session_established_ = false;
    bool previous_ready_ = false;
    bool previous_fault_ = false;
    bool safe_off_timing_ = false;
    bool fault_suppressed_ = false;
    bool melody_active_ = false;
    uint32_t safe_off_since_ms_ = 0;
    uint32_t melody_started_ms_ = 0;
    uint32_t fault_started_ms_ = 0;
    Tone tone_ = Tone::Silent;
};
} // namespace buzzer

#endif
