#ifndef SSR_SWERVE_RUNTIME_H
#define SSR_SWERVE_RUNTIME_H

#include "swerve_codegen/SwerveControl.h"

namespace chassis
{
class SwerveRuntime
{
public:
    using Input = SwerveController::ExtU_SwerveControl_T;
    using Output = SwerveController::ExtY_SwerveControl_T;

    explicit SwerveRuntime(SwerveController &controller) : controller_(controller) {}

    void Initialize();
    bool Step(const Input &input);
    const Output &GetOutput() const { return output_; }
    bool IsHomed() const { return homed_; }

private:
    static bool InputsFinite(const Input &input);
    static void MakeSafeInput(Input &input);

    SwerveController &controller_;
    Output output_{};
    bool initialized_ = false;
    bool homed_ = false;
};
} // namespace chassis
#endif
