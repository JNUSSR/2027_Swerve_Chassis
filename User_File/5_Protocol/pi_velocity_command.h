#ifndef PI_VELOCITY_COMMAND_H
#define PI_VELOCITY_COMMAND_H

#include <stddef.h>
#include <stdint.h>

namespace pi_command
{
constexpr uint32_t kTimeoutMs = 150;
constexpr size_t kFrameSize = 13;

struct Snapshot
{
    bool has_frame = false;
    bool online = false;
    bool armed = false;
    uint8_t sequence = 0;
    uint32_t last_frame_ms = 0;
    uint32_t frame_count = 0;
    float twist[3]{}; // forward, left, counterclockwise
};

class Parser
{
public:
    void Reset();
    size_t Feed(const uint8_t *data, size_t length, uint32_t now_ms);
    Snapshot GetSnapshot(uint32_t now_ms) const;

private:
    void Consume(uint8_t byte, uint32_t now_ms);
    bool DecodeFrame(uint32_t now_ms);

    uint8_t buffer_[kFrameSize]{};
    size_t buffered_ = 0;
    Snapshot snapshot_{};
};
} // namespace pi_command

// Called from the USB CDC receive interrupt and the chassis task.
void PiCommand_Receive(const uint8_t *data, uint16_t length, uint32_t now_ms);
pi_command::Snapshot PiCommand_GetSnapshot(uint32_t now_ms);

#endif
