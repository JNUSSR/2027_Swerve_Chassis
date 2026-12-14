#include "swerve_runtime.h"

#include <cmath>

namespace chassis
{
bool SwerveRuntime::InputsFinite(const Input &input)
{
    if (!std::isfinite(input.Chassis_Input_Bus_yaw) ||
        !std::isfinite(input.Chassis_Input_Bus_gyro_z))
        return false;
    for (float value : input.Chassis_Input_Bus_twist)
        if (!std::isfinite(value)) return false;
    for (float value : input.Chassis_Input_Bus_dm_pos)
        if (!std::isfinite(value)) return false;
    for (float value : input.Chassis_Input_Bus_dji_vel)
        if (!std::isfinite(value)) return false;
    return true;
}

void SwerveRuntime::MakeSafeInput(Input &input)
{
    input.Chassis_Input_Bus_enable = false;
    input.Chassis_Input_Bus_yaw =
        std::isfinite(input.Chassis_Input_Bus_yaw) ? input.Chassis_Input_Bus_yaw : 0.0F;
    input.Chassis_Input_Bus_gyro_z =
        std::isfinite(input.Chassis_Input_Bus_gyro_z) ? input.Chassis_Input_Bus_gyro_z : 0.0F;
    for (float &value : input.Chassis_Input_Bus_twist) value = 0.0F;
    for (float &value : input.Chassis_Input_Bus_dm_pos)
        if (!std::isfinite(value)) value = 0.0F;
    for (float &value : input.Chassis_Input_Bus_dji_vel)
        if (!std::isfinite(value)) value = 0.0F;
}

void SwerveRuntime::Initialize()
{
    if (initialized_) return;
    controller_.initialize();
    output_ = Output{};
    homed_ = false;
    initialized_ = true;
}

bool SwerveRuntime::Step(const Input &input)
{
    if (!initialized_) return false;

    const bool validInput = InputsFinite(input);
    Input modelInput = input;
    if (!modelInput.Chassis_Input_Bus_enable || !validInput)
        MakeSafeInput(modelInput);

    const bool homedBeforeStep = homed_;
    if (modelInput.Chassis_Input_Bus_enable && !homedBeforeStep)
    {
        for (float &value : modelInput.Chassis_Input_Bus_twist) value = 0.0F;
        for (float &value : modelInput.Chassis_Input_Bus_dji_vel) value = 0.0F;
    }

    controller_.setExternalInputs(&modelInput);
    controller_.step();
    output_ = controller_.getExternalOutputs();
    homed_ = modelInput.Chassis_Input_Bus_enable &&
        output_.Chassis_Output_Bus_ready;

    bool validOutput = true;
    for (float value : output_.Chassis_Output_Bus_dji_current)
        validOutput = validOutput && std::isfinite(value);
    for (float value : output_.Chassis_Output_Bus_dm_p_cmd)
        validOutput = validOutput && std::isfinite(value);
    for (float value : output_.Chassis_Output_Bus_dm_v_des)
        validOutput = validOutput && std::isfinite(value);
    for (float value : output_.Chassis_Output_Bus_dm_kp)
        validOutput = validOutput && std::isfinite(value);
    for (float value : output_.Chassis_Output_Bus_dm_kd)
        validOutput = validOutput && std::isfinite(value);

    if (!modelInput.Chassis_Input_Bus_enable || !homedBeforeStep || !homed_)
        for (float &value : output_.Chassis_Output_Bus_dji_current) value = 0.0F;

    if (!validOutput)
    {
        output_ = Output{};
        homed_ = false;
        return false;
    }
    return !input.Chassis_Input_Bus_enable || validInput;
}
} // namespace chassis
