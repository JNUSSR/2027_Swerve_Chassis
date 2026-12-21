#ifndef SSR_LOCAL_ODOMETRY_H
#define SSR_LOCAL_ODOMETRY_H

#include "3_Module/Imu/imu_sample.h"
#include "3_Module/Chassis/ibus_chassis_control.h"

namespace odometry
{
// Same order and motor signs as SwerveControl: FL, FR, RR, RL.
struct Geometry
{
    float x_m[4]{};
    float y_m[4]{};
    float steering_offset_rad[4]{};
    float wheel_radius_m = 0.0f;
    float max_wheel_speed_m_s = 0.0f;
    bool drivetrain_consistent = false;
};

struct Wheel
{
    uint64_t drive_timestamp_us = 0U; // TIM5 at CAN RX dispatch, not motor sample time.
    uint64_t steer_timestamp_us = 0U;
    float output_omega_rad_s = 0.0f; // Signed gearbox output shaft speed.
    float steer_position_rad = 0.0f;
    float steer_omega_rad_s = 0.0f;
    bool drive_seen = false;
    bool steer_seen = false;
};

struct Input
{
    uint64_t now_us = 0U; // Snapshot time, read after copying all observations.
    imu::Sample imu;
    Wheel wheels[4];
    chassis::State state = chassis::State::Disabled;
    bool ready = false;
    bool reset_requested = false; // One-shot, consumed by the task.
};

enum class Quality : uint32_t { Inactive, Invalid, Degraded, Nominal };
enum Flag : uint32_t
{
    NoFlags = 0U,
    Reset = 1U << 0,
    BadTime = 1U << 1,
    BadImu = 1U << 2,
    BadGeometry = 1U << 3,
    InsufficientWheels = 1U << 4,
    Slip = 1U << 5,
    YawDiscontinuity = 1U << 6,
    SourceChanged = 1U << 7,
    Reanchored = 1U << 8
};

struct Status
{
    uint64_t timestamp_us = 0U;
    uint64_t last_integration_us = 0U;
    uint64_t reset_timestamp_us = 0U;
    double x_m = 0.0;
    double y_m = 0.0;
    double yaw_unwrapped_rad = 0.0;
    float yaw_rad = 0.0f;
    float vx_base_m_s = 0.0f;
    float vy_base_m_s = 0.0f;
    float vx_odom_m_s = 0.0f;
    float vy_odom_m_s = 0.0f;
    float yaw_rate_rad_s = 0.0f;
    float measured_vx_m_s = 0.0f;
    float measured_vy_m_s = 0.0f;
    float wheel_yaw_rate_rad_s = 0.0f; // Independent unconstrained least squares.
    float wheel_gyro_error_rad_s = 0.0f; // Diagnostic only, never estimates bias.
    float residual_m_s[4]{};
    float residual_rms_m_s = 0.0f; // All valid wheels, including rejected ones.
    uint32_t drive_age_us[4]{};
    uint32_t steer_age_us[4]{};
    uint32_t imu_age_us = UINT32_MAX;
    uint32_t reset_count = 0U;
    uint32_t integrated_count = 0U;
    uint32_t rejected_count = 0U;
    uint32_t slip_count = 0U;
    uint32_t flags = NoFlags;
    uint32_t valid_mask = 0U;
    uint32_t inlier_mask = 0U;
    uint32_t slip_mask = 0U;
    Quality quality = Quality::Inactive;
    bool active = false;
    bool translation_valid = false;
    bool heading_valid = false;
};

class LocalOdometry
{
public:
    const Status &Update(const Input &input, const Geometry &geometry);
    const Status &GetStatus() const { return status_; }

    static constexpr uint32_t kImuMaxAgeUs = 5000U;
    static constexpr uint32_t kAccelMaxAgeUs = 10000U;
    static constexpr uint32_t kDriveMaxAgeUs = 10000U;
    static constexpr uint32_t kSteerMaxAgeUs = 20000U;
    static constexpr uint32_t kMaxStepUs = 5000U;
    static constexpr float kVelocityTauS = 0.01f;
    static constexpr float kResidualFloorMps = 0.08f;
    static constexpr float kResidualFraction = 0.08f;

private:
    Status status_;
    uint64_t previous_us_ = 0U;
    uint64_t previous_gyro_us_ = 0U;
    uint64_t previous_attitude_us_ = 0U;
    float previous_yaw_ = 0.0f;
    float yaw_origin_ = 0.0f;
    imu::Source previous_source_ = imu::Source::Unknown;
    bool was_active_ = false;
    bool have_time_ = false;
    bool have_heading_ = false;
    bool have_translation_ = false;
};
} // namespace odometry
#endif
