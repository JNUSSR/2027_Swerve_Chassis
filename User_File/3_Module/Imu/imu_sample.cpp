#include "imu_sample.h"

#include <cmath>

namespace imu
{
namespace
{
bool Finite(const Vec3 &v)
{
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

bool Normalize(const Quaternion &q, Quaternion &out)
{
    const float norm2 = q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z;
    if (!std::isfinite(norm2) || norm2 < 1.0e-12f) return false;
    const float scale = 1.0f / std::sqrt(norm2);
    out.w = q.w * scale;
    out.x = q.x * scale;
    out.y = q.y * scale;
    out.z = q.z * scale;
    return true;
}

Vec3 Rotate(const Quaternion &q, const Vec3 &v)
{
    Vec3 out;
    out.x = (1.0f - 2.0f * (q.y * q.y + q.z * q.z)) * v.x +
        2.0f * (q.x * q.y - q.w * q.z) * v.y +
        2.0f * (q.x * q.z + q.w * q.y) * v.z;
    out.y = 2.0f * (q.x * q.y + q.w * q.z) * v.x +
        (1.0f - 2.0f * (q.x * q.x + q.z * q.z)) * v.y +
        2.0f * (q.y * q.z - q.w * q.x) * v.z;
    out.z = 2.0f * (q.x * q.z - q.w * q.y) * v.x +
        2.0f * (q.y * q.z + q.w * q.x) * v.y +
        (1.0f - 2.0f * (q.x * q.x + q.y * q.y)) * v.z;
    return out;
}
}

Sample ToBaseLink(const Observation &observation, const Mounting &mounting)
{
    Sample out;
    out.world_from_base = observation.world_from_sensor;
    out.gyro_rad_s.x = observation.gyro_rad_s.x - observation.gyro_bias_rad_s.x;
    out.gyro_rad_s.y = observation.gyro_rad_s.y - observation.gyro_bias_rad_s.y;
    out.gyro_rad_s.z = observation.gyro_rad_s.z - observation.gyro_bias_rad_s.z;
    out.gyro_bias_rad_s = observation.gyro_bias_rad_s;
    out.specific_force_m_s2 = observation.specific_force_m_s2;
    out.yaw_rad = observation.yaw_rad;
    out.attitude_timestamp_us = observation.attitude_timestamp_us;
    out.gyro_timestamp_us = observation.gyro_timestamp_us;
    out.accel_timestamp_us = observation.accel_timestamp_us;
    out.sequence = observation.sequence;
    out.source = observation.source;
    out.rest_detected = observation.rest_detected;
    out.health = observation.available && observation.source != Source::Unknown ?
        Healthy : SourceUnavailable;
    if (!Finite(out.gyro_rad_s) || !Finite(out.gyro_bias_rad_s) ||
        !Finite(out.specific_force_m_s2))
        out.health |= InvalidVector;
    if (out.attitude_timestamp_us == 0U || out.gyro_timestamp_us == 0U ||
        out.accel_timestamp_us == 0U)
        out.health |= MissingTimestamp;

    Quaternion sensor, mount;
    if (!Normalize(observation.world_from_sensor, sensor) || !std::isfinite(out.yaw_rad))
        out.health |= InvalidOrientation;
    if (!Normalize(mounting.base_from_sensor, mount) || !Finite(mounting.position_base_m))
        out.health |= InvalidMounting;
    if ((out.health & (InvalidOrientation | InvalidMounting)) != 0U) return out;

    // Preserve the validated BMI088 control channels bit for bit at identity.
    if (mount.x == 0.0f && mount.y == 0.0f && mount.z == 0.0f)
    {
        out.world_from_base = sensor;
        return out;
    }
    out.gyro_rad_s = Rotate(mount, out.gyro_rad_s);
    out.gyro_bias_rad_s = Rotate(mount, out.gyro_bias_rad_s);
    out.specific_force_m_s2 = Rotate(mount, out.specific_force_m_s2);
    Quaternion &q = out.world_from_base;
    // world_from_base = world_from_sensor * conjugate(base_from_sensor).
    q.w = sensor.w * mount.w + sensor.x * mount.x + sensor.y * mount.y + sensor.z * mount.z;
    q.x = -sensor.w * mount.x + sensor.x * mount.w - sensor.y * mount.z + sensor.z * mount.y;
    q.y = -sensor.w * mount.y + sensor.x * mount.z + sensor.y * mount.w - sensor.z * mount.x;
    q.z = -sensor.w * mount.z - sensor.x * mount.y + sensor.y * mount.x + sensor.z * mount.w;
    out.yaw_rad = std::atan2(2.0f * (q.w * q.z + q.x * q.y),
                            1.0f - 2.0f * (q.y * q.y + q.z * q.z));
    if (!Finite(out.gyro_rad_s) || !Finite(out.gyro_bias_rad_s) ||
        !Finite(out.specific_force_m_s2))
        out.health |= InvalidVector;
    return out;
}
} // namespace imu
