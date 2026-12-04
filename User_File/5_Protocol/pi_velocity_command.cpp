#include "pi_velocity_command.h"

#include "3_Module/Chassis/ibus_chassis_control.h"

namespace pi_command
{
namespace
{
constexpr uint8_t kMagic0 = 0xA5;
constexpr uint8_t kMagic1 = 0x5A;
constexpr uint8_t kVersion = 1;
constexpr uint8_t kArmedFlag = 0x01;

uint16_t Crc16(const uint8_t *data, size_t length)
{
    uint16_t crc = 0xFFFFU;
    for (size_t i = 0; i < length; ++i)
    {
        crc ^= static_cast<uint16_t>(data[i]) << 8;
        for (unsigned bit = 0; bit < 8; ++bit)
            crc = (crc & 0x8000U) ? static_cast<uint16_t>((crc << 1) ^ 0x1021U) :
                static_cast<uint16_t>(crc << 1);
    }
    return crc;
}

int16_t ReadI16(const uint8_t *data)
{
    const uint16_t bits = static_cast<uint16_t>(data[0]) |
        (static_cast<uint16_t>(data[1]) << 8);
    return static_cast<int16_t>(bits);
}
} // namespace

void Parser::Reset()
{
    buffered_ = 0;
    snapshot_ = Snapshot{};
}

size_t Parser::Feed(const uint8_t *data, size_t length, uint32_t now_ms)
{
    if (data == nullptr) return 0;
    size_t accepted = 0;
    for (size_t i = 0; i < length; ++i)
    {
        const uint32_t previous_count = snapshot_.frame_count;
        Consume(data[i], now_ms);
        if (snapshot_.frame_count != previous_count) ++accepted;
    }
    return accepted;
}

void Parser::Consume(uint8_t byte, uint32_t now_ms)
{
    if (buffered_ == 0)
    {
        if (byte == kMagic0) buffer_[buffered_++] = byte;
        return;
    }
    if (buffered_ == 1 && byte != kMagic1)
    {
        buffered_ = byte == kMagic0 ? 1U : 0U;
        if (buffered_ != 0) buffer_[0] = byte;
        return;
    }

    buffer_[buffered_++] = byte;
    if (buffered_ != kFrameSize) return;

    if (DecodeFrame(now_ms))
    {
        buffered_ = 0;
        return;
    }

    for (size_t i = 1; i < kFrameSize; ++i)
        if (buffer_[i] == kMagic0 && i + 1 < kFrameSize && buffer_[i + 1] == kMagic1)
        {
            buffered_ = kFrameSize - i;
            for (size_t j = 0; j < buffered_; ++j) buffer_[j] = buffer_[i + j];
            return;
        }
    buffered_ = buffer_[kFrameSize - 1] == kMagic0 ? 1U : 0U;
    if (buffered_ != 0) buffer_[0] = kMagic0;
}

bool Parser::DecodeFrame(uint32_t now_ms)
{
    if (buffer_[0] != kMagic0 || buffer_[1] != kMagic1 || buffer_[2] != kVersion ||
        (buffer_[3] & static_cast<uint8_t>(~kArmedFlag)) != 0U)
        return false;

    const uint16_t received_crc = static_cast<uint16_t>(buffer_[11]) |
        (static_cast<uint16_t>(buffer_[12]) << 8);
    if (Crc16(buffer_, 11) != received_crc) return false;

    Snapshot next{};
    next.has_frame = true;
    next.online = true;
    next.armed = (buffer_[3] & kArmedFlag) != 0U;
    next.sequence = buffer_[4];
    next.last_frame_ms = now_ms;
    next.frame_count = snapshot_.frame_count + 1U;
    next.twist[0] = static_cast<float>(ReadI16(&buffer_[5])) * 0.001f;
    next.twist[1] = static_cast<float>(ReadI16(&buffer_[7])) * 0.001f;
    next.twist[2] = static_cast<float>(ReadI16(&buffer_[9])) * 0.001f;
    chassis::LimitTwist(next.twist, 2);
    snapshot_ = next;
    return true;
}

Snapshot Parser::GetSnapshot(uint32_t now_ms) const
{
    Snapshot result = snapshot_;
    result.online = result.has_frame && (now_ms - result.last_frame_ms) < kTimeoutMs;
    if (!result.online)
    {
        result.armed = false;
        result.twist[0] = result.twist[1] = result.twist[2] = 0.0f;
    }
    return result;
}
} // namespace pi_command
