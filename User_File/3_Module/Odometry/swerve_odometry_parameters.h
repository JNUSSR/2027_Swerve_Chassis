#ifndef SSR_SWERVE_ODOMETRY_PARAMETERS_H
#define SSR_SWERVE_ODOMETRY_PARAMETERS_H

#include "local_odometry.h"
#include "3_Module/Chassis/swerve_codegen/SwerveControl.h"

#include <cmath>

namespace odometry
{
const SwerveController::P_SwerveControl_T &ModelParameters();

inline Geometry FromModelParameters(const SwerveController::P_SwerveControl_T &p)
{
    Geometry geometry;
    const float half_x = p.SwerveChassisLength * 0.5f;
    const float half_y = p.SwerveChassisWidth * 0.5f;
    geometry.x_m[0] = geometry.x_m[1] = half_x;
    geometry.x_m[2] = geometry.x_m[3] = -half_x;
    geometry.y_m[0] = geometry.y_m[3] = half_y;
    geometry.y_m[1] = geometry.y_m[2] = -half_y;
    for (unsigned i = 0; i < 4; ++i)
        geometry.steering_offset_rad[i] = p.u_Swerve_Kinematics_SteeringOffset[i];
    geometry.wheel_radius_m = p.SwerveWheelRadius;
    // BSP conversion is fixed at initialization. Detect an inconsistent XCP edit.
    geometry.drivetrain_consistent =
        std::isfinite(p.SwerveGearRatio) &&
        std::fabs(p.SwerveGearRatio - chassis::kDriveGearRatio) < 1.0e-4f &&
        std::isfinite(half_x) && std::isfinite(half_y) &&
        half_x > 0.0f && half_y > 0.0f;
    if (geometry.drivetrain_consistent)
        geometry.max_wheel_speed_m_s = p.SwerveDriveMaxSpeed *
            p.SwerveWheelRadius / p.SwerveGearRatio;
    return geometry;
}
} // namespace odometry
#endif
