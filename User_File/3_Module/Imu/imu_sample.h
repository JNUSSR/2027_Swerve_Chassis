#ifndef SSR_IMU_SAMPLE_H
#define SSR_IMU_SAMPLE_H

#include <cstdint>

namespace imu
{
struct Vec3
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Quaternion
{
    float w = 1.0f;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

enum class Source : uint32_t { Unknown, Bmi088, EpsonG365 };
enum Health : uint32_t
{
    Healthy = 0U,
    SourceUnavailable = 1U << 0,
    InvalidOrientation = 1U << 1,
    InvalidVector = 1U << 2,
    InvalidMounting = 1U << 3,
    MissingTimestamp = 1U << 4
};

struct Mounting
{
    Quaternion base_from_sensor;
    Vec3 position_base_m; // Reserved. No lever-arm correction in Stage 3.1.
};

// All source drivers supply SI units and timestamps in the common TIM5 epoch.
// world_from_sensor maps sensor axes into an up-positive inertial frame.
// A source with NED attitude must convert its world reference before publishing.
struct Observation
{
    Quaternion world_from_sensor;
    Vec3 gyro_rad_s;
    Vec3 gyro_bias_rad_s;
    Vec3 specific_force_m_s2;
    float yaw_rad = 0.0f; // Estimator ZYX yaw, matching world_from_sensor.
    uint64_t attitude_timestamp_us = 0U;
    uint64_t gyro_timestamp_us = 0U;
    uint64_t accel_timestamp_us = 0U;
    uint32_t sequence = 0U;
    Source source = Source::Unknown;
    bool available = false;
    bool rest_detected = false;
};

// Vectors are base_link FLU. Orientation maps base_link into the source's
// up-positive inertial frame. Specific force includes gravity at rest.
struct Sample
{
    Quaternion world_from_base;
    Vec3 gyro_rad_s; // Bias already removed exactly once.
    Vec3 gyro_bias_rad_s;
    Vec3 specific_force_m_s2;
    float yaw_rad = 0.0f;
    uint64_t attitude_timestamp_us = 0U;
    uint64_t gyro_timestamp_us = 0U;
    uint64_t accel_timestamp_us = 0U;
    uint32_t sequence = 0U;
    Source source = Source::Unknown;
    uint32_t health = SourceUnavailable;
    bool rest_detected = false;
};

Sample ToBaseLink(const Observation &observation, const Mounting &mounting = Mounting{});
} // namespace imu
#endif
