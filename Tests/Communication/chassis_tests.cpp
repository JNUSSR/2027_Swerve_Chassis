#include "3_Module/Chassis/ibus_chassis_control.h"
#include "3_Module/Chassis/swerve_runtime.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <limits>

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(1); } } while (0)

static ibus::Snapshot Remote(bool on)
{
    ibus::Snapshot remote{};
    remote.has_frame = remote.online = true;
    for (auto &channel : remote.channels) channel = 1500;
    remote.channels[6] = on ? 2000 : 1000;
    remote.channels[8] = 1000;
    return remote;
}

static chassis::Feedback Healthy(uint32_t now, uint32_t sequence = 1)
{
    chassis::Feedback feedback{};
    for (unsigned i = 0; i < 8; ++i)
    {
        feedback.seen[i] = true;
        feedback.rx_ms[i] = now;
        feedback.rx_sequence[i] = sequence;
    }
    for (auto &status : feedback.dm_status) status = 1;
    return feedback;
}

static void Enable(chassis::IbusChassisControl &control, uint32_t now)
{
    auto off_with_moved_stick = Remote(false);
    off_with_moved_stick.channels[0] = 1600;
    control.Update(off_with_moved_stick, Healthy(now), now);
    control.Update(Remote(false), Healthy(now), now);
    CHECK(control.SawOff());
    control.Update(Remote(false), Healthy(now + 199), now + 199);
    CHECK(control.GetState() == chassis::State::Disabled);
    control.Update(Remote(true), Healthy(now + 200), now + 200);
    CHECK(control.GetState() == chassis::State::Acquiring);
    control.Update(Remote(true), Healthy(now + 201), now + 201);
    CHECK(control.GetState() == chassis::State::Acquiring);
    control.Update(Remote(true), Healthy(now + 202, 2), now + 202);
    CHECK(control.GetState() == chassis::State::Controlling);
}

static void TestMapping()
{
    auto remote = Remote(true);
    auto command = chassis::DecodeRemote(remote);
    CHECK(command.valid && command.neutral && command.switch_on);
    remote.channels[1] = 2000;
    unsigned index = 0;
    for (uint16_t gear : {1000, 1500, 2000})
    {
        remote.channels[8] = gear;
        command = chassis::DecodeRemote(remote);
        CHECK(command.valid && !command.neutral);
        const float expected_linear[3] = {0.6f, 1.2f, 2.0f};
        CHECK(std::fabs(command.twist[0] - expected_linear[index]) < 1e-6f);
        CHECK(command.twist[1] == 0.0f && command.twist[2] == 0.0f);
        auto rotation_only = Remote(true);
        rotation_only.channels[8] = gear;
        rotation_only.channels[3] = 1000;
        const auto yaw = chassis::DecodeRemote(rotation_only);
        CHECK(std::fabs(yaw.twist[2] - static_cast<float>(index + 1)) < 1e-6f);
        ++index;
    }
    remote.channels[0] = 2000;
    remote.channels[1] = 1000;
    remote.channels[3] = 2000;
    command = chassis::DecodeRemote(remote);
    CHECK(command.twist[0] < 0 && command.twist[1] < 0 && command.twist[2] < 0);
    remote = Remote(true);
    remote.channels[0] = 1530;
    remote.channels[1] = 1470;
    CHECK(chassis::DecodeRemote(remote).neutral);
    remote.channels[0] = 1531;
    CHECK(!chassis::DecodeRemote(remote).neutral);
    remote.channels[0] = 0;
    CHECK(!chassis::DecodeRemote(remote).valid);
    remote = Remote(true);
    remote.channels[2] = 0;
    remote.channels[4] = 65535;
    CHECK(chassis::DecodeRemote(remote).valid);
    remote.channels[6] = 1500;
    CHECK(!chassis::DecodeRemote(remote).valid);
    remote = Remote(true);
    remote.channels[8] = 1750;
    CHECK(!chassis::DecodeRemote(remote).valid);
    CHECK(std::fabs(chassis::kDriveGearRatio * 20.0f - 384.0641711f) < 0.0001f);
    CHECK(chassis::kCurrentScale * 10.0f == 8192.0f);
}

static void TestCombinedSpeedLimit()
{
    const float expected_linear[3] = {0.6f, 1.2f, 2.0f};
    const float expected_yaw[3] = {1.0f, 2.0f, 3.0f};
    for (unsigned gear = 0; gear < 3; ++gear)
    for (uint16_t forward : {1000, 1250, 1500, 1750, 2000})
    for (uint16_t lateral : {1000, 1250, 1500, 1750, 2000})
    for (uint16_t yaw : {1000, 1250, 1500, 1750, 2000})
    {
        auto remote = Remote(true);
        remote.channels[8] = static_cast<uint16_t>(1000 + 500 * gear);
        remote.channels[1] = forward;
        remote.channels[0] = lateral;
        remote.channels[3] = yaw;
        const auto command = chassis::DecodeRemote(remote);
        CHECK(command.valid);
        const float vx = command.twist[0], vy = command.twist[1], wz = command.twist[2];
        CHECK(std::hypot(vx, vy) <= expected_linear[gear] + 1e-6f);
        CHECK(std::fabs(wz) <= expected_yaw[gear] + 1e-6f);
        CHECK((forward - 1500) * vx >= 0.0f);
        CHECK((1500 - lateral) * vy >= 0.0f);
        CHECK((1500 - yaw) * wz >= 0.0f);
        for (float x : {-0.34f, 0.34f})
        for (float y : {-0.34f, 0.34f})
        {
            const double wheel_speed = std::hypot(static_cast<double>(vx) - wz * y,
                static_cast<double>(vy) + wz * x);
            const double shaft_speed = wheel_speed / 0.05 * (3591.0 / 187.0);
            CHECK(shaft_speed <= 800.0);
        }
    }
    auto diagonal = Remote(true);
    diagonal.channels[8] = 2000;
    diagonal.channels[0] = 1000;
    diagonal.channels[1] = 2000;
    auto command = chassis::DecodeRemote(diagonal);
    CHECK(std::fabs(std::hypot(command.twist[0], command.twist[1]) - 2.0f) < 1e-6f);
    CHECK(command.twist[0] == command.twist[1]);

    auto mixed = Remote(true);
    mixed.channels[8] = 2000;
    mixed.channels[1] = 2000;
    mixed.channels[3] = 1000;
    command = chassis::DecodeRemote(mixed);
    CHECK(command.twist[0] < 2.0f && command.twist[2] < 3.0f);
    CHECK(std::fabs(command.twist[0] / command.twist[2] - 2.0f / 3.0f) < 1e-6f);
}

static void TestEnableAndFaults()
{
    chassis::IbusChassisControl control;
    control.Update(Remote(true), Healthy(0), 0);
    control.Update(Remote(true), Healthy(300), 300);
    CHECK(control.GetState() == chassis::State::Disabled && !control.SawOff());
    Enable(control, 400);
    CHECK(control.GetEnableCount() == 1);
    auto missing = Healthy(603, 3);
    missing.rx_ms[2] = 403;
    control.Update(Remote(true), missing, 603);
    CHECK(control.GetState() == chassis::State::Disabled);
    CHECK(control.GetStopReason() == chassis::StopReason::MotorOffline);
    control.Update(Remote(true), Healthy(900, 4), 900);
    control.Update(Remote(true), Healthy(1500, 5), 1500);
    CHECK(control.GetState() == chassis::State::Disabled);
    Enable(control, 1600);
    auto disconnected = Remote(true);
    disconnected.online = false;
    control.Update(disconnected, Healthy(1803), 1803);
    CHECK(control.GetStopReason() == chassis::StopReason::RemoteOffline);
    control.Update(Remote(true), Healthy(2000), 2000);
    CHECK(control.GetState() == chassis::State::Disabled);
    Enable(control, 2100);
    control.Update(Remote(false), Healthy(2303), 2303);
    CHECK(control.GetState() == chassis::State::Disabled);
    Enable(control, 2400);
    auto fault = Healthy(2603);
    fault.dm_status[0] = 10;
    control.Update(Remote(true), fault, 2603);
    CHECK(control.GetStopReason() == chassis::StopReason::DmFault);
    control.Update(Remote(true), Healthy(3000), 3000);
    CHECK(control.GetState() == chassis::State::Disabled);
    Enable(control, 3100);
    auto dm_silent = Healthy(3303);
    dm_silent.seen[7] = false;
    control.Update(Remote(true), dm_silent, 3303);
    CHECK(control.GetStopReason() == chassis::StopReason::MotorOffline);

    chassis::IbusChassisControl stalled;
    stalled.Update(Remote(false), Healthy(0), 0);
    stalled.Update(Remote(true), Healthy(200), 200);
    CHECK(stalled.GetState() == chassis::State::Acquiring);
    stalled.Update(Remote(true), Healthy(400), 400);
    CHECK(stalled.GetState() == chassis::State::Disabled);
    CHECK(stalled.GetStopReason() == chassis::StopReason::AcquisitionTimeout);
    stalled.Update(Remote(true), Healthy(401, 2), 401);
    CHECK(stalled.GetState() == chassis::State::Disabled);

    chassis::IbusChassisControl not_neutral;
    not_neutral.Update(Remote(false), Healthy(0), 0);
    auto moved = Remote(true);
    moved.channels[0] = 1600;
    not_neutral.Update(moved, Healthy(500), 500);
    CHECK(not_neutral.GetState() == chassis::State::Disabled);
    not_neutral.Update(Remote(true), Healthy(501), 501);
    not_neutral.Update(Remote(true), Healthy(700), 700);
    CHECK(not_neutral.GetState() == chassis::State::Disabled);
    not_neutral.Update(Remote(true), Healthy(701), 701);
    CHECK(not_neutral.GetState() == chassis::State::Acquiring);

    chassis::IbusChassisControl wrap;
    Enable(wrap, UINT32_MAX - 100);
    CHECK(wrap.GetEnableCount() == 1);
}

static void SameOutput(const chassis::SwerveRuntime::Output &a,
                       const chassis::SwerveRuntime::Output &b)
{
    CHECK(a.Chassis_Output_Bus_ready == b.Chassis_Output_Bus_ready);
    for (unsigned i = 0; i < 4; ++i)
    {
        CHECK(a.Chassis_Output_Bus_dji_current[i] == b.Chassis_Output_Bus_dji_current[i]);
        CHECK(a.Chassis_Output_Bus_dm_p_cmd[i] == b.Chassis_Output_Bus_dm_p_cmd[i]);
        CHECK(a.Chassis_Output_Bus_dm_v_des[i] == b.Chassis_Output_Bus_dm_v_des[i]);
        CHECK(a.Chassis_Output_Bus_dm_kp[i] == b.Chassis_Output_Bus_dm_kp[i]);
        CHECK(a.Chassis_Output_Bus_dm_kd[i] == b.Chassis_Output_Bus_dm_kd[i]);
    }
}

static void CheckDisabledOutput(const chassis::SwerveRuntime::Output &output)
{
    CHECK(!output.Chassis_Output_Bus_ready);
    for (float value : output.Chassis_Output_Bus_dji_current) CHECK(value == 0.0F);
    for (float value : output.Chassis_Output_Bus_dm_p_cmd) CHECK(value == 0.0F);
    for (float value : output.Chassis_Output_Bus_dm_v_des) CHECK(value == 0.0F);
    for (float value : output.Chassis_Output_Bus_dm_kp) CHECK(value == 0.0F);
    for (float value : output.Chassis_Output_Bus_dm_kd) CHECK(value == 0.0F);
}

static void TestGeneratedRuntime()
{
    using Runtime = chassis::SwerveRuntime;
    SwerveController dirtyController;
    SwerveController freshController;
    Runtime dirty(dirtyController);
    Runtime fresh(freshController);
    CHECK(!dirty.Step(Runtime::Input{}));
    dirty.Initialize();
    fresh.Initialize();

    Runtime::Input input{};
    input.Chassis_Input_Bus_yaw = std::numeric_limits<float>::quiet_NaN();
    input.Chassis_Input_Bus_gyro_z = std::numeric_limits<float>::infinity();
    input.Chassis_Input_Bus_dm_pos[0] = std::numeric_limits<float>::quiet_NaN();
    input.Chassis_Input_Bus_dji_vel[0] = std::numeric_limits<float>::infinity();
    CHECK(dirty.Step(input));
    CHECK(!dirty.IsHomed());
    CheckDisabledOutput(dirty.GetOutput());

    input = Runtime::Input{};
    input.Chassis_Input_Bus_enable = true;
    for (unsigned step = 0; step < 2000 && !dirty.IsHomed(); ++step)
    {
        CHECK(dirty.Step(input));
        if (!dirty.IsHomed())
            for (float value : dirty.GetOutput().Chassis_Output_Bus_dji_current)
                CHECK(value == 0.0F);
        for (unsigned i = 0; i < 4; ++i)
            input.Chassis_Input_Bus_dm_pos[i] =
                dirty.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
    }
    CHECK(dirty.IsHomed());

    for (unsigned step = 0; step < 4000; ++step)
    {
        input.Chassis_Input_Bus_yaw = 0.2F * std::sin(step * 0.003F);
        input.Chassis_Input_Bus_gyro_z = 0.1F * std::cos(step * 0.002F);
        input.Chassis_Input_Bus_twist[0] = 0.1F * std::sin(step * 0.01F);
        input.Chassis_Input_Bus_twist[1] = 0.07F;
        input.Chassis_Input_Bus_twist[2] = 0.05F;
        for (unsigned i = 0; i < 4; ++i)
        {
            input.Chassis_Input_Bus_dm_pos[i] = 0.5F * std::sin(step * 0.02F + i);
            input.Chassis_Input_Bus_dji_vel[i] = 20.0F * std::cos(step * 0.01F + i);
        }
        CHECK(dirty.Step(input));
    }

    input = Runtime::Input{};
    input.Chassis_Input_Bus_yaw = std::numeric_limits<float>::quiet_NaN();
    input.Chassis_Input_Bus_gyro_z = std::numeric_limits<float>::infinity();
    input.Chassis_Input_Bus_dm_pos[1] = std::numeric_limits<float>::quiet_NaN();
    CHECK(dirty.Step(input));
    CHECK(!dirty.IsHomed());
    CheckDisabledOutput(dirty.GetOutput());

    input = Runtime::Input{};
    input.Chassis_Input_Bus_enable = true;
    input.Chassis_Input_Bus_twist[0] = 0.1F;
    for (float &position : input.Chassis_Input_Bus_dm_pos) position = 0.8F;
    for (unsigned step = 0; step < 2000 && !dirty.IsHomed(); ++step)
    {
        CHECK(dirty.Step(input));
        CHECK(fresh.Step(input));
        SameOutput(dirty.GetOutput(), fresh.GetOutput());
        if (!dirty.IsHomed())
            for (float value : dirty.GetOutput().Chassis_Output_Bus_dji_current)
                CHECK(value == 0.0F);
        for (unsigned i = 0; i < 4; ++i)
        {
            input.Chassis_Input_Bus_dm_pos[i] =
                dirty.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
            input.Chassis_Input_Bus_dji_vel[i] = 10.0F;
        }
    }
    CHECK(dirty.IsHomed() && fresh.IsHomed());

    bool hasCurrent = false;
    for (unsigned step = 0; step < 500; ++step)
    {
        input.Chassis_Input_Bus_twist[0] = 0.2F;
        input.Chassis_Input_Bus_twist[1] = 0.07F;
        input.Chassis_Input_Bus_twist[2] = -0.05F;
        CHECK(dirty.Step(input));
        CHECK(fresh.Step(input));
        SameOutput(dirty.GetOutput(), fresh.GetOutput());
        for (float value : dirty.GetOutput().Chassis_Output_Bus_dji_current)
            hasCurrent = hasCurrent || std::fabs(value) > 1.0e-5F;
        for (unsigned i = 0; i < 4; ++i)
            input.Chassis_Input_Bus_dm_pos[i] =
                dirty.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
    }
    CHECK(hasCurrent);

    bool yawChangedSteering = false;
    auto levelInput = input;
    for (unsigned step = 0; step < 300; ++step)
    {
        input.Chassis_Input_Bus_yaw = 0.0F;
        input.Chassis_Input_Bus_twist[0] = 0.15F;
        input.Chassis_Input_Bus_twist[1] = 0.0F;
        input.Chassis_Input_Bus_twist[2] = 0.0F;
        levelInput = input;
        CHECK(dirty.Step(input));
        CHECK(fresh.Step(levelInput));
        for (unsigned i = 0; i < 4; ++i)
        {
            input.Chassis_Input_Bus_dm_pos[i] =
                dirty.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
            levelInput.Chassis_Input_Bus_dm_pos[i] =
                fresh.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
        }
    }
    for (unsigned step = 0; step < 200; ++step)
    {
        input.Chassis_Input_Bus_yaw = 0.25F;
        input.Chassis_Input_Bus_twist[0] = 0.15F;
        input.Chassis_Input_Bus_twist[1] = 0.0F;
        input.Chassis_Input_Bus_twist[2] = 0.0F;
        levelInput.Chassis_Input_Bus_twist[0] = 0.15F;
        levelInput.Chassis_Input_Bus_twist[1] = 0.0F;
        levelInput.Chassis_Input_Bus_twist[2] = 0.0F;
        levelInput.Chassis_Input_Bus_yaw = 0.0F;
        CHECK(dirty.Step(input));
        CHECK(fresh.Step(levelInput));
        for (unsigned i = 0; i < 4; ++i)
        {
            yawChangedSteering = yawChangedSteering ||
                std::fabs(dirty.GetOutput().Chassis_Output_Bus_dm_p_cmd[i] -
                          fresh.GetOutput().Chassis_Output_Bus_dm_p_cmd[i]) > 1.0e-5F ||
                std::fabs(dirty.GetOutput().Chassis_Output_Bus_dji_current[i] -
                          fresh.GetOutput().Chassis_Output_Bus_dji_current[i]) > 1.0e-5F ||
                std::fabs(dirty.GetOutput().Chassis_Output_Bus_dm_v_des[i] -
                          fresh.GetOutput().Chassis_Output_Bus_dm_v_des[i]) > 1.0e-5F;
            input.Chassis_Input_Bus_dm_pos[i] =
                dirty.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
            levelInput.Chassis_Input_Bus_dm_pos[i] =
                fresh.GetOutput().Chassis_Output_Bus_dm_p_cmd[i];
        }
    }
    CHECK(yawChangedSteering);

    input.Chassis_Input_Bus_yaw = std::numeric_limits<float>::quiet_NaN();
    CHECK(!dirty.Step(input));
    for (float value : dirty.GetOutput().Chassis_Output_Bus_dji_current)
        CHECK(value == 0.0F);
    CHECK(!dirty.IsHomed());
    input = Runtime::Input{};
    input.Chassis_Input_Bus_yaw = std::numeric_limits<float>::quiet_NaN();
    input.Chassis_Input_Bus_gyro_z = std::numeric_limits<float>::infinity();
    input.Chassis_Input_Bus_dm_pos[2] = std::numeric_limits<float>::quiet_NaN();
    CHECK(dirty.Step(input));
    CheckDisabledOutput(dirty.GetOutput());
}

int main()
{
    TestMapping();
    TestCombinedSpeedLimit();
    TestEnableAndFaults();
    TestGeneratedRuntime();
    std::puts("Chassis mapping, safety policy and generated runtime tests passed.");
}
