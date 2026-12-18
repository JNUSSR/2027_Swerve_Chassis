#include "3_Module/Odometry/swerve_odometry_parameters.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <limits>

namespace
{
constexpr float pi = 3.14159265358979323846f;
void Near(double actual, double expected, double tolerance = 1.0e-4)
{
    if (!std::isfinite(actual) || std::fabs(actual - expected) > tolerance)
    {
        std::fprintf(stderr, "%.12g != %.12g (+/- %.3g)\n", actual, expected, tolerance);
        assert(false);
    }
}

struct Fixture
{
    odometry::LocalOdometry estimator;
    odometry::Geometry geometry = odometry::FromModelParameters(odometry::ModelParameters());
    odometry::Input input;
    Fixture()
    {
        input.now_us = 1000000U;
        input.state = chassis::State::Controlling;
        input.ready = true;
        Sense(0.0f, 0.0f, 0.0f, 0.0f);
    }
    void Sense(float vx, float vy, float wz, float yaw, bool flipped = false)
    {
        input.imu.health = imu::Healthy;
        input.imu.source = imu::Source::Bmi088;
        input.imu.yaw_rad = std::remainder(yaw, 2.0f * pi);
        input.imu.world_from_base.w = std::cos(yaw / 2);
        input.imu.world_from_base.z = std::sin(yaw / 2);
        input.imu.gyro_rad_s.z = wz;
        input.imu.gyro_timestamp_us = input.imu.attitude_timestamp_us =
            input.imu.accel_timestamp_us = input.now_us;
        for (unsigned i = 0; i < 4; ++i)
        {
            auto &wheel = input.wheels[i];
            wheel.drive_seen = wheel.steer_seen = true;
            wheel.drive_timestamp_us = wheel.steer_timestamp_us = input.now_us;
            wheel.steer_omega_rad_s = 0;
            const float x = vx - wz * geometry.y_m[i];
            const float y = vy + wz * geometry.x_m[i];
            const float angle = std::atan2(y, x);
            wheel.output_omega_rad_s = std::hypot(x, y) / geometry.wheel_radius_m;
            wheel.steer_position_rad = geometry.steering_offset_rad[i] - angle;
            if (flipped && i % 2 == 0)
            {
                wheel.output_omega_rad_s = -wheel.output_omega_rad_s;
                wheel.steer_position_rad -= pi;
            }
            if (flipped && i % 2 == 1) wheel.steer_position_rad += 2 * pi;
        }
    }
    const odometry::Status &Update() { return estimator.Update(input, geometry); }
    const odometry::Status &Tick(float vx, float vy, float wz, float yaw = 0, bool flip = false)
    {
        input.now_us += 1000U;
        Sense(vx, vy, wz, yaw, flip);
        return Update();
    }
};

void TestParameters()
{
    auto p = odometry::ModelParameters();
    auto g = odometry::FromModelParameters(p);
    assert(g.drivetrain_consistent);
    Near(g.x_m[0], 0.34);
    Near(g.y_m[1], -0.34);
    Near(g.x_m[2], -0.34);
    Near(g.y_m[3], 0.34);
    for (unsigned i = 0; i < 4; ++i)
        assert(g.steering_offset_rad[i] == p.u_Swerve_Kinematics_SteeringOffset[i]);
    p.SwerveChassisLength = 1.2f;
    p.SwerveChassisWidth = 0.4f;
    p.SwerveWheelRadius = 0.08f;
    p.u_Swerve_Kinematics_SteeringOffset[2] = 1.5f;
    g = odometry::FromModelParameters(p);
    Near(g.x_m[2], -0.6);
    Near(g.y_m[0], 0.2);
    Near(g.wheel_radius_m, 0.08);
    Near(g.steering_offset_rad[2], 1.5);
    p.SwerveGearRatio += 1;
    assert(!odometry::FromModelParameters(p).drivetrain_consistent);
    p.SwerveGearRatio = 0;
    assert(!odometry::FromModelParameters(p).drivetrain_consistent);
}

void TestStraight()
{
    for (unsigned direction = 0; direction < 16; ++direction)
    {
        Fixture f;
        const float angle = direction * pi / 8;
        const float vx = 0.8f * std::cos(angle), vy = 0.8f * std::sin(angle);
        f.Sense(vx, vy, 0, 1.2f, true);
        const auto &reset = f.Update();
        assert(reset.reset_count == 1U && reset.x_m == 0 && reset.yaw_rad == 0);
        for (unsigned i = 1; i <= 2000; ++i) f.Tick(vx, vy, 0, 1.2f, true);
        const auto &s = f.estimator.GetStatus();
        Near(s.x_m, 2.0 * vx);
        Near(s.y_m, 2.0 * vy);
        Near(s.vx_base_m_s, vx);
        Near(s.vy_base_m_s, vy);
        assert(s.quality == odometry::Quality::Nominal && s.valid_mask == 15U);
        assert(s.inlier_mask == 15U && s.slip_mask == 0U && s.integrated_count == 2000U);
    }
}

void TestTrajectories()
{
    for (int sign = -1; sign <= 1; sign += 2)
    {
        Fixture f;
        f.Sense(0.7f, 0.2f, sign * 0.8f, 2.9f, true);
        f.Update();
        for (unsigned i = 1; i <= 20000U; ++i)
            f.Tick(0.7f, 0.2f, sign * 0.8f, 2.9f + sign * 0.0008f * i, true);
        const double theta = sign * 16.0;
        const double x = (0.7 * std::sin(theta) + 0.2 * (std::cos(theta) - 1)) / (sign * 0.8);
        const double y = (0.7 * (1 - std::cos(theta)) + 0.2 * std::sin(theta)) / (sign * 0.8);
        const auto &s = f.estimator.GetStatus();
        Near(s.x_m, x, 0.0006);
        Near(s.y_m, y, 0.0006);
        Near(s.yaw_unwrapped_rad, theta, 0.001);
        Near(s.wheel_yaw_rate_rad_s, sign * 0.8f);
        Near(s.wheel_gyro_error_rad_s, 0);
        assert(s.reset_count == 1U && s.quality == odometry::Quality::Nominal);
    }
    Fixture spin;
    spin.Sense(0, 0, 3, -2.9f);
    spin.Update();
    for (unsigned i = 1; i <= 12000; ++i)
        spin.Tick(0, 0, 3, -2.9f + 0.003f * i);
    Near(spin.estimator.GetStatus().x_m, 0);
    Near(spin.estimator.GetStatus().y_m, 0);
    Near(spin.estimator.GetStatus().yaw_unwrapped_rad, 36, 0.002);

    // Tiny increments near zero can be smaller than one ULP of local yaw.
    Fixture slow;
    slow.Sense(0, 0, 0, -2.5f);
    slow.Update();
    for (unsigned i = 1; i <= 2500; ++i)
        slow.Tick(0, 0, 1, -2.5f + 0.001f * i);
    for (unsigned i = 1; i <= 20000; ++i)
        slow.Tick(0, 0, 0.00005f, 5.0e-8f * i);
    Near(slow.estimator.GetStatus().yaw_rad, 2.501, 5.0e-7);
    Near(slow.estimator.GetStatus().yaw_unwrapped_rad, 2.501, 5.0e-7);

    // Very large accelerations are intentionally irrelevant to translation.
    Fixture no_accel;
    no_accel.Update();
    for (unsigned i = 0; i < 1000; ++i)
    {
        no_accel.input.now_us += 1000;
        no_accel.Sense(0, 0, 0, 0);
        no_accel.input.imu.specific_force_m_s2.x = 100.0f;
        no_accel.Update();
    }
    Near(no_accel.estimator.GetStatus().x_m, 0);
}

void TestSlip()
{
    for (unsigned bad = 0; bad < 4; ++bad)
    {
        Fixture f;
        f.Sense(0.8f, 0, 0, 0);
        f.Update();
        for (unsigned i = 0; i < 1000; ++i)
        {
            f.input.now_us += 1000;
            f.Sense(0.8f, 0, 0, 0);
            f.input.wheels[bad].output_omega_rad_s *= 2.5f;
            const auto &s = f.Update();
            Near(s.measured_vx_m_s, 0.8f);
            assert(s.slip_mask == (1U << bad));
            assert(s.inlier_mask == (15U ^ (1U << bad)));
            assert(s.quality == odometry::Quality::Degraded);
            assert(s.residual_m_s[bad] > 1.1f);
        }
        Near(f.estimator.GetStatus().x_m, 0.8f);
        assert(f.estimator.GetStatus().slip_count == 1000U);
    }
    Fixture split;
    split.Sense(0.8f, 0, 0, 0);
    split.Update();
    split.input.now_us += 1000;
    split.Sense(0.8f, 0, 0, 0);
    split.input.wheels[0].output_omega_rad_s *= 2;
    split.input.wheels[1].output_omega_rad_s *= 2;
    const auto &s = split.Update();
    assert(!s.translation_valid && s.heading_valid);
    assert(s.flags & odometry::Slip);
    Near(s.x_m, 0);
    Near(s.vx_base_m_s, 0);
    split.Tick(0.8f, 0, 0);
    Near(split.estimator.GetStatus().x_m, 0); // No interpolation across rejection.
    split.Tick(0.8f, 0, 0);
    Near(split.estimator.GetStatus().x_m, 0.0008);

    Fixture wrong_spin;
    wrong_spin.Sense(0, 0, 2, 0);
    wrong_spin.input.imu.gyro_rad_s.z = 0;
    const auto &r = wrong_spin.Update();
    assert(!r.translation_valid && r.heading_valid);
    assert(r.flags & odometry::Slip);
    Near(r.wheel_yaw_rate_rad_s, 2);
    Near(r.yaw_rad, 0);
}

void TestStateAndReset()
{
    Fixture f;
    f.input.state = chassis::State::Disabled;
    assert(f.Update().reset_count == 0);
    for (unsigned i = 0; i < 10; ++i) f.Tick(1, 0, 0, 1);
    Near(f.estimator.GetStatus().x_m, 0);
    f.input.state = chassis::State::Acquiring;
    for (unsigned i = 0; i < 10; ++i) f.Tick(1, 0, 0, 2);
    assert(f.estimator.GetStatus().reset_count == 0);
    f.input.state = chassis::State::Controlling;
    f.input.ready = false;
    f.Tick(1, 0, 0, 2.5f);
    assert(f.estimator.GetStatus().reset_count == 0);
    f.input.ready = true;
    const auto &zero = f.Tick(1, 0, 0, -2.9f);
    assert(zero.reset_count == 1 && zero.x_m == 0 && zero.yaw_rad == 0);
    f.Tick(1, 0, 0, -2.9f);
    Near(f.estimator.GetStatus().x_m, 0.001);
    f.input.reset_requested = true;
    assert(f.Tick(1, 0, 0, -2).reset_count == 2);
    assert(f.estimator.GetStatus().last_integration_us == 0U);
    f.input.reset_requested = false;
    Near(f.estimator.GetStatus().x_m, 0);
    Near(f.estimator.GetStatus().yaw_rad, 0);

    // All real fault types feed Disabled into the independent estimator.
    for (unsigned reason = static_cast<unsigned>(chassis::StopReason::RemoteOffline);
         reason <= static_cast<unsigned>(chassis::StopReason::CanTxFault); ++reason)
    {
        chassis::IbusChassisControl control;
        control.Stop(static_cast<chassis::StopReason>(reason));
        f.input.state = control.GetState();
        const auto count = f.estimator.GetStatus().reset_count;
        const double x = f.estimator.GetStatus().x_m;
        for (unsigned i = 0; i < 10; ++i) f.Tick(1, 0, 0, 2);
        Near(f.estimator.GetStatus().x_m, x);
        assert(!f.estimator.GetStatus().heading_valid);
        f.input.state = chassis::State::Controlling;
        const auto &s = f.Tick(0, 0, 0, 2);
        assert(s.reset_count == count + 1 && s.yaw_rad == 0 && s.x_m == 0);
    }
    f.input.ready = false;
    f.Tick(1, 0, 0);
    const auto n = f.estimator.GetStatus().reset_count;
    f.input.ready = true;
    f.input.reset_requested = true;
    assert(f.Tick(1, 0, 0).reset_count == n + 1); // Coincident requests coalesce.
    f.input.reset_requested = false;
    f.input.state = chassis::State::Disabled;
    f.Tick(1, 0, 0);
    f.input.reset_requested = true;
    assert(f.Tick(1, 0, 0).reset_count == n + 2); // Manual reset also works inactive.
}

void TestInvalidSensorsAndTime()
{
    for (unsigned bad = 0; bad < 13; ++bad)
    {
        Fixture f;
        f.Update();
        f.input.now_us += 1000;
        f.Sense(1, 0, 0, 0);
        switch (bad)
        {
        case 0: f.input.imu.health = imu::SourceUnavailable; break;
        case 1: f.input.imu.gyro_timestamp_us = 0; break;
        case 2: f.input.imu.gyro_timestamp_us = UINT64_MAX; break;
        case 3: f.input.imu.gyro_timestamp_us = f.input.now_us - 5001; break;
        case 4: f.input.imu.attitude_timestamp_us = f.input.now_us - 5001; break;
        case 5: f.input.imu.accel_timestamp_us = f.input.now_us - 10001; break;
        case 6: f.input.imu.yaw_rad = std::numeric_limits<float>::quiet_NaN(); break;
        case 7: f.input.imu.gyro_rad_s.z = std::numeric_limits<float>::infinity(); break;
        case 8: f.input.imu.gyro_rad_s.z = 21; break;
        case 9: f.input.imu.yaw_rad = 0.5f; break;
        case 10: f.input.imu.source = imu::Source::EpsonG365; break;
        case 11: f.input.now_us -= 1000; break; // Duplicate cycle time.
        case 12: f.input.now_us += 10000; break;
        }
        const auto &invalid = f.Update();
        assert(!invalid.translation_valid && !invalid.heading_valid);
        Near(invalid.x_m, 0);
        assert(invalid.reset_count == 1);
        if (bad == 10) assert(invalid.flags & odometry::SourceChanged);
        f.input.now_us += 1000;
        f.Sense(1, 0, 0, 2);
        if (bad == 10) f.input.imu.source = imu::Source::EpsonG365;
        const auto &resumed = f.Update();
        Near(resumed.x_m, 0);
        Near(resumed.yaw_rad, 0);
        assert(resumed.translation_valid && resumed.heading_valid && resumed.reset_count == 1);
    }
    Fixture unhealthy_reset;
    unhealthy_reset.input.imu.health = imu::SourceUnavailable;
    assert(unhealthy_reset.Update().reset_count == 1);
    unhealthy_reset.Tick(1, 0, 0, 2);
    assert(unhealthy_reset.estimator.GetStatus().reset_count == 1);
    Near(unhealthy_reset.estimator.GetStatus().x_m, 0);

    Fixture large_time;
    large_time.input.now_us = 3600000000ULL - 500;
    large_time.Sense(1, 0, 0, 0);
    large_time.Update();
    for (unsigned i = 0; i < 4000; ++i) large_time.Tick(1, 0, 0);
    Near(large_time.estimator.GetStatus().x_m, 4);
    assert(large_time.estimator.GetStatus().timestamp_us > 3600000000ULL);

    Fixture extrapolated;
    extrapolated.Sense(0, 0, 1, 0);
    extrapolated.Update();
    // Reuse a DRDY for 1 ms. The current heading is extrapolated with gyro.
    extrapolated.input.now_us += 1000;
    Near(extrapolated.Update().yaw_rad, 0.001);
    extrapolated.Tick(0, 0, 1, 0.002f);
    Near(extrapolated.estimator.GetStatus().yaw_rad, 0.002);
}

void TestWheelInputs()
{
    for (unsigned bad = 0; bad < 11; ++bad)
    {
        Fixture f;
        f.Sense(1, 0, 0, 0);
        f.Update();
        f.input.now_us += 1000;
        f.Sense(1, 0, 0, 0);
        auto &wheel = f.input.wheels[0];
        switch (bad)
        {
        case 0: wheel.drive_seen = false; break;
        case 1: wheel.steer_seen = false; break;
        case 2: wheel.drive_timestamp_us = 0; break;
        case 3: wheel.drive_timestamp_us = f.input.now_us + 1; break;
        case 4: wheel.drive_timestamp_us = f.input.now_us - 10001; break;
        case 5: wheel.steer_timestamp_us = f.input.now_us - 20001; break;
        case 6: wheel.output_omega_rad_s = std::numeric_limits<float>::quiet_NaN(); break;
        case 7: wheel.steer_position_rad = std::numeric_limits<float>::infinity(); break;
        case 8: wheel.steer_omega_rad_s = 46; break;
        case 9: wheel.output_omega_rad_s = 1.0e38f; break;
        case 10: wheel.steer_position_rad = 13; break;
        }
        const auto &s = f.Update();
        assert(s.translation_valid && s.valid_mask == 14 && s.inlier_mask == 14);
        assert(s.quality == odometry::Quality::Degraded);
        Near(s.x_m, 0.001);
        f.input.now_us += 1000;
        f.input.wheels[0].drive_seen = false;
        f.input.wheels[1].drive_seen = false;
        assert(!f.Update().translation_valid);
    }
    Fixture skew;
    skew.Sense(0.7f, 0.2f, 0.3f, 0);
    for (auto &w : skew.input.wheels)
    {
        w.steer_timestamp_us -= 5000;
        w.steer_omega_rad_s = 2;
        w.steer_position_rad -= 0.01f;
    }
    const auto &s = skew.Update();
    Near(s.measured_vx_m_s, 0.7);
    Near(s.measured_vy_m_s, 0.2);
    Fixture bad_geometry;
    bad_geometry.Update();
    bad_geometry.geometry.drivetrain_consistent = false;
    assert(bad_geometry.Tick(1, 0, 0).flags & odometry::BadGeometry);
    bad_geometry.geometry.drivetrain_consistent = true;
    bad_geometry.geometry.wheel_radius_m = std::numeric_limits<float>::quiet_NaN();
    assert(bad_geometry.Tick(1, 0, 0).flags & odometry::BadGeometry);
}

void TestFilter()
{
    Fixture f;
    f.Update();
    for (unsigned i = 1; i <= 100; ++i)
    {
        const auto &s = f.Tick(1, 0, 0);
        const double time = i * 0.001;
        Near(s.vx_base_m_s, 1 - std::exp(-time / 0.01), 3.0e-6);
        Near(s.x_m, time - 0.01 * (1 - std::exp(-time / 0.01)), 3.0e-6);
    }
    for (unsigned i = 0; i < 300; ++i) f.Tick(0, 0, 0);
    Near(f.estimator.GetStatus().x_m, 0.1, 3.0e-6); // Filter conserves total travel.
}

void TestVariableTimingAndGeometry()
{
    Fixture f;
    for (unsigned i = 0; i < 4; ++i)
    {
        f.geometry.x_m[i] *= 1.7f;
        f.geometry.y_m[i] *= 0.6f;
        f.geometry.steering_offset_rad[i] += i * 0.31f;
    }
    f.geometry.wheel_radius_m = 0.08f;
    f.geometry.max_wheel_speed_m_s = 4.0f;
    f.Sense(-0.4f, 0.3f, -0.5f, 2.7f, true);
    f.Update();
    uint64_t time = 0;
    for (unsigned i = 0; i < 10000; ++i)
    {
        const uint32_t dt = 600 + i % 9 * 100;
        f.input.now_us += dt;
        time += dt;
        f.Sense(-0.4f, 0.3f, -0.5f, 2.7f - 0.5f * (time * 1.0e-6f), true);
        const auto &s = f.Update();
        assert(s.translation_valid && s.heading_valid);
        Near(s.wheel_yaw_rate_rad_s, -0.5f);
    }
    const double theta = -0.5 * time * 1.0e-6;
    Near(f.estimator.GetStatus().x_m,
        (-0.4 * std::sin(theta) + 0.3 * (std::cos(theta) - 1)) / -0.5, 0.0005);
    Near(f.estimator.GetStatus().y_m,
        (-0.4 * (1 - std::cos(theta)) + 0.3 * std::sin(theta)) / -0.5, 0.0005);

    Fixture boundary;
    boundary.Sense(1, 0, 0, 0);
    boundary.Update();
    boundary.input.now_us += 5000;
    boundary.Sense(1, 0, 0, 0);
    boundary.input.imu.gyro_timestamp_us -= 5000;
    boundary.input.imu.attitude_timestamp_us -= 5000;
    boundary.input.imu.accel_timestamp_us -= 10000;
    for (auto &w : boundary.input.wheels)
    {
        w.drive_timestamp_us -= 10000;
        w.steer_timestamp_us -= 20000;
    }
    const auto &s = boundary.Update();
    assert(s.translation_valid && s.heading_valid);
    Near(s.x_m, 0.005);
}
}

int main()
{
    TestParameters();
    TestStraight();
    TestTrajectories();
    TestSlip();
    TestStateAndReset();
    TestInvalidSensorsAndTime();
    TestWheelInputs();
    TestFilter();
    TestVariableTimingAndGeometry();
    std::puts("Odometry kinematics, trajectories, slip, resets, faults, timestamps and filtering passed");
}
