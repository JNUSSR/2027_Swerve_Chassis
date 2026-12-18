#include "bmi088_imu_adapter.h"

namespace imu
{
Sample FromBmi088(const Struct_BMI088_Attitude &attitude, const Mounting &mounting)
{
    Observation source;
    source.world_from_sensor.w = attitude.quat.w;
    source.world_from_sensor.x = attitude.quat.x;
    source.world_from_sensor.y = attitude.quat.y;
    source.world_from_sensor.z = attitude.quat.z;
    source.gyro_rad_s.x = attitude.gyro.x;
    source.gyro_rad_s.y = attitude.gyro.y;
    source.gyro_rad_s.z = attitude.gyro.z;
    source.gyro_bias_rad_s.x = attitude.gyro_bias.x;
    source.gyro_bias_rad_s.y = attitude.gyro_bias.y;
    source.gyro_bias_rad_s.z = attitude.gyro_bias.z;
    source.specific_force_m_s2.x = attitude.accel.x;
    source.specific_force_m_s2.y = attitude.accel.y;
    source.specific_force_m_s2.z = attitude.accel.z;
    source.yaw_rad = attitude.euler.yaw;
    // VQF integrates orientation at gyro DRDYs. An accel-only publication must
    // never refresh the angular measurement time.
    source.attitude_timestamp_us = attitude.gyro_timestamp_us;
    source.gyro_timestamp_us = attitude.gyro_timestamp_us;
    source.accel_timestamp_us = attitude.accel_timestamp_us;
    source.sequence = attitude.sequence;
    source.source = Source::Bmi088;
    source.available = !attitude.recovering;
    source.rest_detected = attitude.rest_detected;
    return ToBaseLink(source, mounting);
}
} // namespace imu
