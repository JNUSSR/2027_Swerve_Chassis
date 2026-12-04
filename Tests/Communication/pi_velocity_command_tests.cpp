#include "5_Protocol/pi_velocity_command.h"

#include <cstdio>
#include <cstdlib>
#include <cstdint>

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(1); } } while (0)

static uint16_t Crc16(const uint8_t *data, size_t length)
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

static void WriteI16(uint8_t *data, int16_t value)
{
    const uint16_t bits = static_cast<uint16_t>(value);
    data[0] = static_cast<uint8_t>(bits);
    data[1] = static_cast<uint8_t>(bits >> 8);
}

static uint8_t *MakeFrame(uint8_t *frame, bool armed, int16_t vx, int16_t vy, int16_t wz)
{
    frame[0] = 0xA5;
    frame[1] = 0x5A;
    frame[2] = 1;
    frame[3] = armed ? 1 : 0;
    frame[4] = 42;
    WriteI16(frame + 5, vx);
    WriteI16(frame + 7, vy);
    WriteI16(frame + 9, wz);
    const uint16_t crc = Crc16(frame, 11);
    frame[11] = static_cast<uint8_t>(crc);
    frame[12] = static_cast<uint8_t>(crc >> 8);
    return frame;
}

int main()
{
    pi_command::Parser parser;
    uint8_t frame[pi_command::kFrameSize]{};
    MakeFrame(frame, true, 500, -250, 100);

    CHECK(parser.Feed(frame, 4, 100) == 0);
    CHECK(!parser.GetSnapshot(100).has_frame);
    CHECK(parser.Feed(frame + 4, sizeof(frame) - 4, 110) == 1);
    auto snapshot = parser.GetSnapshot(110);
    CHECK(snapshot.has_frame && snapshot.online && snapshot.armed);
    CHECK(snapshot.frame_count == 1 && snapshot.sequence == 42);
    CHECK(snapshot.twist[0] == 0.5f && snapshot.twist[1] == -0.25f && snapshot.twist[2] == 0.1f);

    frame[11] ^= 0x01;
    CHECK(parser.Feed(frame, sizeof(frame), 120) == 0);
    CHECK(parser.GetSnapshot(120).frame_count == 1);
    snapshot = parser.GetSnapshot(260);
    CHECK(!snapshot.online && !snapshot.armed);
    CHECK(snapshot.twist[0] == 0.0f && snapshot.twist[1] == 0.0f && snapshot.twist[2] == 0.0f);

    MakeFrame(frame, true, 30000, 30000, 30000);
    CHECK(parser.Feed(frame, sizeof(frame), 270) == 1);
    snapshot = parser.GetSnapshot(270);
    CHECK(snapshot.twist[0] < 2.0f && snapshot.twist[1] < 2.0f && snapshot.twist[2] < 3.0f);

    std::puts("Pi velocity frame parsing, CRC and timeout tests passed.");
}
