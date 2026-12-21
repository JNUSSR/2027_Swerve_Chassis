#include "swerve_odometry_parameters.h"

namespace odometry
{
namespace
{
using Parameters = SwerveController::P_SwerveControl_T;

// Embedded Coder provides no getter for the private static table. C++ permits
// naming it in an explicit instantiation. Keep the binding in this TU only,
// so both XCP and odometry see the same object without a mangled symbol name.
struct ParameterTag
{
    friend const Parameters &ReadParameters(ParameterTag);
};

template <Parameters *Table>
struct ParameterBinding
{
    friend const Parameters &ReadParameters(ParameterTag) { return *Table; }
};

template struct ParameterBinding<&SwerveController::SwerveControl_P>;
}

const Parameters &ModelParameters()
{
    return ReadParameters(ParameterTag{});
}
} // namespace odometry
