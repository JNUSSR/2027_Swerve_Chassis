#include "3_Module/Imu/bmi088_imu_adapter.h"
#include "3_Module/Chassis/swerve_runtime.h"
#include "3_Module/Odometry/swerve_odometry_parameters.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

namespace
{
constexpr float pi = 3.14159265358979323846f;
bool Near(float a, float b) { return std::fabs(a - b) < 2.0e-6f; }
imu::Observation Healthy()
{
    imu::Observation observation;
    observation.available = true;
    observation.source = imu::Source::EpsonG365;
    observation.attitude_timestamp_us = observation.gyro_timestamp_us =
        observation.accel_timestamp_us = 123456789012ULL;
    observation.specific_force_m_s2.z = 9.788f;
    return observation;
}

void TestMounting()
{
    auto observation = Healthy();
    observation.gyro_rad_s.x = 2.0f;
    observation.gyro_bias_rad_s.x = 0.2f;
    imu::Mounting mount;
    mount.base_from_sensor.w = std::cos(pi / 4.0f);
    mount.base_from_sensor.z = std::sin(pi / 4.0f);
    mount.position_base_m.x = 2.0f; // Reserved lever arm never changes the result.
    const auto sample = imu::ToBaseLink(observation, mount);
    assert(sample.health == imu::Healthy);
    assert(Near(sample.gyro_rad_s.x, 0.0f) && Near(sample.gyro_rad_s.y, 1.8f));
    assert(Near(sample.gyro_bias_rad_s.y, 0.2f));
    assert(Near(sample.yaw_rad, -pi / 2.0f));
    assert(Near(sample.world_from_base.w, mount.base_from_sensor.w));
    assert(Near(sample.world_from_base.z, -mount.base_from_sensor.z));
    assert(sample.source == imu::Source::EpsonG365);
    assert(sample.gyro_timestamp_us == observation.gyro_timestamp_us);

    // Sensor FRD -> body FLU is a proper 180-degree rotation about X.
    // A future NED source must additionally convert its inertial reference.
    mount.base_from_sensor = {};
    mount.base_from_sensor.w = 0.0f;
    mount.base_from_sensor.x = 1.0f;
    observation.gyro_rad_s.z = 3.0f;
    auto flipped = imu::ToBaseLink(observation, mount);
    assert(Near(flipped.gyro_rad_s.z, -3.0f));
    assert(Near(flipped.specific_force_m_s2.z, -9.788f));
    mount.base_from_sensor = {};
    mount.base_from_sensor.w = -2.0f;
    flipped = imu::ToBaseLink(observation, mount);
    assert(flipped.yaw_rad == observation.yaw_rad);
    assert(flipped.gyro_rad_s.z == 3.0f);
}

void TestInvalid()
{
    const float nan = std::numeric_limits<float>::quiet_NaN();
    auto bad = Healthy();
    bad.available = false;
    assert(imu::ToBaseLink(bad).health & imu::SourceUnavailable);
    bad = Healthy();
    bad.source = imu::Source::Unknown;
    assert(imu::ToBaseLink(bad).health & imu::SourceUnavailable);
    bad = Healthy();
    bad.world_from_sensor.w = 0.0f;
    assert(imu::ToBaseLink(bad).health & imu::InvalidOrientation);
    bad.world_from_sensor.w = nan;
    assert(imu::ToBaseLink(bad).health & imu::InvalidOrientation);
    bad = Healthy();
    bad.yaw_rad = nan;
    assert(imu::ToBaseLink(bad).health & imu::InvalidOrientation);
    bad = Healthy();
    bad.gyro_rad_s.z = nan;
    assert(imu::ToBaseLink(bad).health & imu::InvalidVector);
    bad = Healthy();
    bad.gyro_bias_rad_s.x = nan;
    assert(imu::ToBaseLink(bad).health & imu::InvalidVector);
    bad = Healthy();
    bad.specific_force_m_s2.y = nan;
    assert(imu::ToBaseLink(bad).health & imu::InvalidVector);
    bad = Healthy();
    bad.gyro_timestamp_us = 0;
    assert(imu::ToBaseLink(bad).health & imu::MissingTimestamp);
    imu::Mounting mount;
    mount.base_from_sensor.w = 0;
    assert(imu::ToBaseLink(Healthy(), mount).health & imu::InvalidMounting);
    mount.base_from_sensor.w = 1;
    mount.position_base_m.z = nan;
    assert(imu::ToBaseLink(Healthy(), mount).health & imu::InvalidMounting);
}

void TestBmiControlEquivalence()
{
    SwerveController legacy_model, adapted_model;
    chassis::SwerveRuntime legacy(legacy_model), adapted(adapted_model);
    legacy.Initialize();
    adapted.Initialize();
    Struct_BMI088_Attitude attitude{};
    attitude.quat.w = 1.0f;
    attitude.accel.z = 9.788f;
    chassis::SwerveRuntime::Input input{};
    odometry::LocalOdometry estimator;
    odometry::Input observations;
    const auto geometry = odometry::FromModelParameters(odometry::ModelParameters());
    bool was_ready = false;
    unsigned edges = 0U;
    for (unsigned tick = 0; tick < 16000U; ++tick)
    {
        const float phase = tick * 0.003f;
        attitude.euler.yaw = std::remainder(phase, 2.0f * pi);
        attitude.quat.w = std::cos(attitude.euler.yaw / 2.0f);
        attitude.quat.z = std::sin(attitude.euler.yaw / 2.0f);
        attitude.gyro.z = 0.3f * std::sin(phase) + 0.02f;
        attitude.gyro_bias.z = 0.017f;
        attitude.gyro_timestamp_us = 5000000ULL + 1000ULL * tick;
        attitude.accel_timestamp_us = attitude.gyro_timestamp_us - 250;
        attitude.timestamp_us = attitude.gyro_timestamp_us + 500; // Accel-only publication.
        attitude.sequence = tick;
        attitude.rest_detected = tick % 7U == 0U;
        attitude.recovering = tick % 31U == 0U;
        const auto sample = imu::FromBmi088(attitude);
        assert(std::memcmp(&sample.yaw_rad, &attitude.euler.yaw, sizeof(float)) == 0);
        const float gyro = attitude.gyro.z - attitude.gyro_bias.z;
        assert(std::memcmp(&sample.gyro_rad_s.z, &gyro, sizeof(float)) == 0);
        assert(sample.attitude_timestamp_us == attitude.gyro_timestamp_us);
        assert(sample.accel_timestamp_us == attitude.accel_timestamp_us);
        assert(sample.sequence == tick && sample.rest_detected == attitude.rest_detected);
        assert(((sample.health & imu::SourceUnavailable) != 0U) == attitude.recovering);
        input.Chassis_Input_Bus_enable = tick % 4000U >= 10U;
        input.Chassis_Input_Bus_field_requested = tick % 2000U > 1000U;
        input.Chassis_Input_Bus_yaw = attitude.euler.yaw;
        input.Chassis_Input_Bus_gyro_z = gyro;
        input.Chassis_Input_Bus_twist[0] = tick % 4000U < 500U ? 0.0f : 0.8f * std::sin(phase);
        input.Chassis_Input_Bus_twist[1] = 0.2f * input.Chassis_Input_Bus_twist[0];
        input.Chassis_Input_Bus_twist[2] = tick % 3000U < 500U ? 0.0f : 0.5f;
        for (unsigned i = 0; i < 4; ++i)
        {
            input.Chassis_Input_Bus_dm_pos[i] =
                odometry::ModelParameters().u_Swerve_Kinematics_SteeringOffset[i];
            input.Chassis_Input_Bus_dji_vel[i] = 20.0f * std::sin(phase);
        }
        auto next = input;
        next.Chassis_Input_Bus_yaw = sample.yaw_rad;
        next.Chassis_Input_Bus_gyro_z = sample.gyro_rad_s.z;
        assert(legacy.Step(input) == adapted.Step(next));
        const auto &a = legacy.GetOutput();
        const auto &b = adapted.GetOutput();
        assert(a.Chassis_Output_Bus_ready == b.Chassis_Output_Bus_ready);
        observations.now_us = attitude.gyro_timestamp_us;
        observations.imu = sample;
        observations.state = input.Chassis_Input_Bus_enable ?
            chassis::State::Controlling : chassis::State::Disabled;
        observations.ready = adapted.IsHomed() && b.Chassis_Output_Bus_ready;
        const auto &status = estimator.Update(observations, geometry);
        if (observations.ready && !was_ready)
        {
            ++edges;
            assert(status.yaw_rad == 0.0f && status.x_m == 0.0 && status.y_m == 0.0);
        }
        assert(status.reset_count == edges);
        was_ready = observations.ready;
        assert(std::memcmp(a.Chassis_Output_Bus_dji_current, b.Chassis_Output_Bus_dji_current, 4 * sizeof(float)) == 0);
        assert(std::memcmp(a.Chassis_Output_Bus_dm_p_cmd, b.Chassis_Output_Bus_dm_p_cmd, 4 * sizeof(float)) == 0);
        assert(std::memcmp(a.Chassis_Output_Bus_dm_v_des, b.Chassis_Output_Bus_dm_v_des, 4 * sizeof(float)) == 0);
        assert(std::memcmp(a.Chassis_Output_Bus_dm_kp, b.Chassis_Output_Bus_dm_kp, 4 * sizeof(float)) == 0);
        assert(std::memcmp(a.Chassis_Output_Bus_dm_kd, b.Chassis_Output_Bus_dm_kd, 4 * sizeof(float)) == 0);
    }
    assert(edges == 4U);
}
}
int main()
{
    TestMounting();
    TestInvalid();
    TestBmiControlEquivalence();
    std::puts("IMU mounting, health, timestamps and 16000-step control equivalence passed");
}
