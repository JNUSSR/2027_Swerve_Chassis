#include "local_odometry.h"

#include <cmath>

namespace odometry
{
namespace
{
constexpr float kPi = 3.14159265358979323846f;

float Wrap(float value)
{
    return std::remainder(value, 2.0f * kPi);
}

uint32_t Age(uint64_t now, uint64_t sample)
{
    if (sample == 0U || sample > now || now - sample >= UINT32_MAX)
        return UINT32_MAX;
    return static_cast<uint32_t>(now - sample);
}

unsigned Count(uint32_t mask)
{
    unsigned n = 0U;
    for (; mask != 0U; mask >>= 1U) n += mask & 1U;
    return n;
}

float Median(const float values[4], uint32_t mask)
{
    float sorted[4];
    unsigned n = 0U;
    for (unsigned i = 0U; i < 4U; ++i)
    {
        if ((mask & (1U << i)) == 0U) continue;
        unsigned j = n++;
        while (j > 0U && sorted[j - 1U] > values[i])
        {
            sorted[j] = sorted[j - 1U];
            --j;
        }
        sorted[j] = values[i];
    }
    return n == 0U ? 0.0f : 0.5f * (sorted[n / 2U] + sorted[(n - 1U) / 2U]);
}

bool ValidGeometry(const Geometry &g)
{
    if (!g.drivetrain_consistent || !std::isfinite(g.wheel_radius_m) ||
        g.wheel_radius_m < 0.001f || g.wheel_radius_m > 1.0f ||
        !std::isfinite(g.max_wheel_speed_m_s) ||
        g.max_wheel_speed_m_s <= 0.0f || g.max_wheel_speed_m_s > 50.0f) return false;
    for (unsigned i = 0U; i < 4U; ++i)
        if (!std::isfinite(g.x_m[i]) || !std::isfinite(g.y_m[i]) ||
            std::fabs(g.x_m[i]) > 5.0f || std::fabs(g.y_m[i]) > 5.0f ||
            !std::isfinite(g.steering_offset_rad[i]) ||
            std::fabs(g.steering_offset_rad[i]) > 12.5f) return false;
    return true;
}
}

const Status &LocalOdometry::Update(const Input &input, const Geometry &geometry)
{
    const float old_vx = status_.vx_base_m_s;
    const float old_vy = status_.vy_base_m_s;
    const bool continuous_translation = have_translation_;
    status_.timestamp_us = input.now_us;
    status_.flags = NoFlags;
    status_.active = input.state == chassis::State::Controlling && input.ready;
    status_.quality = status_.active ? Quality::Invalid : Quality::Inactive;
    status_.translation_valid = status_.heading_valid = false;
    status_.vx_base_m_s = status_.vy_base_m_s = 0.0f;
    status_.vx_odom_m_s = status_.vy_odom_m_s = 0.0f;
    status_.yaw_rate_rad_s = 0.0f;
    status_.measured_vx_m_s = status_.measured_vy_m_s = 0.0f;
    status_.wheel_yaw_rate_rad_s = status_.wheel_gyro_error_rad_s = 0.0f;
    status_.valid_mask = status_.inlier_mask = status_.slip_mask = 0U;
    status_.residual_rms_m_s = 0.0f;
    for (unsigned i = 0; i < 4; ++i)
    {
        status_.drive_age_us[i] = Age(input.now_us, input.wheels[i].drive_timestamp_us);
        status_.steer_age_us[i] = Age(input.now_us, input.wheels[i].steer_timestamp_us);
        status_.residual_m_s[i] = 0.0f;
    }
    status_.imu_age_us = Age(input.now_us, input.imu.gyro_timestamp_us);
    const bool reset = input.reset_requested || (status_.active && !was_active_);
    was_active_ = status_.active;
    if (reset)
    {
        status_.x_m = status_.y_m = status_.yaw_unwrapped_rad = 0.0;
        status_.yaw_rad = 0.0f;
        status_.reset_timestamp_us = input.now_us;
        status_.last_integration_us = 0U;
        ++status_.reset_count;
        status_.flags |= Reset;
        have_heading_ = false;
        have_translation_ = false;
        previous_source_ = imu::Source::Unknown;
        previous_gyro_us_ = previous_attitude_us_ = 0U;
    }
    const bool valid_time = have_time_ && input.now_us > previous_us_ &&
        input.now_us - previous_us_ <= kMaxStepUs;
    const float dt = valid_time ? static_cast<float>(input.now_us - previous_us_) * 1.0e-6f : 0.0f;
    previous_us_ = input.now_us;
    have_time_ = true;
    have_translation_ = false;
    if (!status_.active)
    {
        have_heading_ = false;
        return status_;
    }
    // Resetting with unhealthy sensors still counts the ready edge. The first
    // subsequent healthy observation anchors yaw without inventing lost motion.
    const auto &imu = input.imu;
    const float wz = imu.gyro_rad_s.z;
    const bool source_changed = previous_source_ != imu::Source::Unknown &&
        previous_source_ != imu.source;
    const bool angular_time_reversed = imu.gyro_timestamp_us < previous_gyro_us_ ||
        imu.attitude_timestamp_us < previous_attitude_us_;
    previous_source_ = imu.source;
    if (imu.health != imu::Healthy || imu.source == imu::Source::Unknown ||
        status_.imu_age_us > kImuMaxAgeUs ||
        Age(input.now_us, imu.attitude_timestamp_us) > kImuMaxAgeUs ||
        Age(input.now_us, imu.accel_timestamp_us) > kAccelMaxAgeUs ||
        !std::isfinite(imu.yaw_rad) || std::fabs(imu.yaw_rad) > kPi + 0.001f ||
        !std::isfinite(wz) || std::fabs(wz) > 20.0f ||
        source_changed || angular_time_reversed)
    {
        status_.flags |= BadImu;
        if (source_changed) status_.flags |= SourceChanged;
        previous_gyro_us_ = previous_attitude_us_ = 0U;
        have_heading_ = false;
        ++status_.rejected_count;
        return status_;
    }
    previous_gyro_us_ = imu.gyro_timestamp_us;
    previous_attitude_us_ = imu.attitude_timestamp_us;
    if (!valid_time && !reset)
    {
        status_.flags |= BadTime;
        have_heading_ = false;
        ++status_.rejected_count;
        return status_;
    }
    const float yaw = Wrap(imu.yaw_rad + wz *
        (static_cast<float>(Age(input.now_us, imu.attitude_timestamp_us)) * 1.0e-6f));
    float delta_yaw = 0.0f;
    const float starting_yaw = status_.yaw_rad;
    if (!have_heading_)
    {
        status_.flags |= Reanchored;
        yaw_origin_ = Wrap(yaw - starting_yaw);
        have_heading_ = true;
    }
    else
    {
        delta_yaw = Wrap(yaw - previous_yaw_);
        // Catch source resets/corruption. Wheels never pull IMU yaw or bias.
        if (std::fabs(delta_yaw) > 0.03f + 20.0f * dt)
        {
            status_.flags |= YawDiscontinuity | BadImu;
            have_heading_ = false;
            ++status_.rejected_count;
            return status_;
        }
    }
    previous_yaw_ = yaw;
    status_.yaw_unwrapped_rad += delta_yaw;
    // Use the IMU reference directly, avoiding accumulated float roundoff.
    if ((status_.flags & Reanchored) == 0U) status_.yaw_rad = Wrap(yaw - yaw_origin_);
    status_.yaw_rate_rad_s = wz;
    status_.heading_valid = true;
    if (!ValidGeometry(geometry))
    {
        status_.flags |= BadGeometry;
        ++status_.rejected_count;
        return status_;
    }

    float wx[4]{}, wy[4]{}, cx[4]{}, cy[4]{}, tolerance2[4]{};
    float mx = 0.0f, my = 0.0f, mwx = 0.0f, mwy = 0.0f;
    for (unsigned i = 0; i < 4; ++i)
    {
        const auto &wheel = input.wheels[i];
        if (!wheel.drive_seen || !wheel.steer_seen ||
            status_.drive_age_us[i] > kDriveMaxAgeUs ||
            status_.steer_age_us[i] > kSteerMaxAgeUs ||
            !std::isfinite(wheel.output_omega_rad_s) ||
            !std::isfinite(wheel.steer_position_rad) ||
            !std::isfinite(wheel.steer_omega_rad_s) ||
            std::fabs(wheel.steer_position_rad) > 12.5f ||
            std::fabs(wheel.steer_omega_rad_s) > 45.0f) continue;
        const float speed = wheel.output_omega_rad_s * geometry.wheel_radius_m;
        if (std::fabs(speed) > 1.25f * geometry.max_wheel_speed_m_s + 0.1f) continue;
        // Compensate the short CAN feedback age using measured steering speed.
        // Drive speed is held, avoiding an acceleration estimate from quantized RPM.
        const float theta = geometry.steering_offset_rad[i] - wheel.steer_position_rad -
            wheel.steer_omega_rad_s * (status_.steer_age_us[i] * 1.0e-6f);
        wx[i] = speed * std::cos(theta);
        wy[i] = speed * std::sin(theta);
        cx[i] = wx[i] + wz * geometry.y_m[i];
        cy[i] = wy[i] - wz * geometry.x_m[i];
        const float tolerance = kResidualFloorMps + kResidualFraction * std::fabs(speed);
        tolerance2[i] = tolerance * tolerance;
        status_.valid_mask |= 1U << i;
        mx += geometry.x_m[i];
        my += geometry.y_m[i];
        mwx += wx[i];
        mwy += wy[i];
    }
    const unsigned valid_count = Count(status_.valid_mask);
    if (valid_count != 0U)
    {
        mx /= valid_count;
        my /= valid_count;
        mwx /= valid_count;
        mwy /= valid_count;
        float numerator = 0.0f, denominator = 0.0f;
        for (unsigned i = 0; i < 4; ++i)
        {
            if ((status_.valid_mask & (1U << i)) == 0U) continue;
            const float x = geometry.x_m[i] - mx, y = geometry.y_m[i] - my;
            numerator += x * (wy[i] - mwy) - y * (wx[i] - mwx);
            denominator += x * x + y * y;
        }
        if (denominator > 1.0e-6f)
            status_.wheel_yaw_rate_rad_s = numerator / denominator;
        status_.wheel_gyro_error_rad_s = status_.wheel_yaw_rate_rad_s - wz;
    }

    // Enumerate the five possible >=3-wheel subsets. Prefer the largest
    // consistent subset, then its least-squares residual. Fixed bounded work.
    float best_x = 0.0f, best_y = 0.0f, best_error = 1.0e30f;
    unsigned best_count = 0U;
    for (uint32_t mask = 1U; mask < 16U; ++mask)
    {
        const unsigned n = Count(mask);
        if (n < 3U || (mask & status_.valid_mask) != mask) continue;
        float x = 0.0f, y = 0.0f, error = 0.0f;
        for (unsigned i = 0; i < 4; ++i)
            if ((mask & (1U << i)) != 0U) { x += cx[i]; y += cy[i]; }
        x /= n;
        y /= n;
        bool consistent = true;
        for (unsigned i = 0; i < 4; ++i)
        {
            if ((mask & (1U << i)) == 0U) continue;
            const float dx = cx[i] - x, dy = cy[i] - y;
            const float r2 = dx * dx + dy * dy;
            error += r2;
            if (r2 > tolerance2[i]) consistent = false;
        }
        if (consistent && (n > best_count || (n == best_count && error < best_error)))
        {
            best_count = n;
            best_error = error;
            best_x = x;
            best_y = y;
            status_.inlier_mask = mask;
        }
    }
    // Median is diagnostic only when no majority can support translation.
    if (best_count == 0U && valid_count != 0U)
    {
        best_x = Median(cx, status_.valid_mask);
        best_y = Median(cy, status_.valid_mask);
    }
    float residual2 = 0.0f;
    for (unsigned i = 0; i < 4; ++i)
    {
        if ((status_.valid_mask & (1U << i)) == 0U) continue;
        const float dx = cx[i] - best_x, dy = cy[i] - best_y;
        const float r2 = dx * dx + dy * dy;
        status_.residual_m_s[i] = std::sqrt(r2);
        residual2 += r2;
        if (r2 > tolerance2[i]) status_.slip_mask |= 1U << i;
    }
    if (valid_count != 0U)
        status_.residual_rms_m_s = std::sqrt(residual2 / valid_count);
    if (status_.slip_mask != 0U || (valid_count >= 3U && best_count == 0U))
    {
        status_.flags |= Slip;
        ++status_.slip_count;
    }
    if (best_count < 3U)
    {
        status_.flags |= InsufficientWheels;
        ++status_.rejected_count;
        return status_;
    }

    status_.measured_vx_m_s = best_x;
    status_.measured_vy_m_s = best_y;
    status_.translation_valid = true;
    have_translation_ = true;
    status_.quality = best_count == 4U ? Quality::Nominal : Quality::Degraded;
    float vx = best_x, vy = best_y;
    if (continuous_translation && !reset && valid_time &&
        (status_.flags & Reanchored) == 0U)
    {
        const float decay = std::exp(-dt / kVelocityTauS);
        vx = best_x + (old_vx - best_x) * decay;
        vy = best_y + (old_vy - best_y) * decay;
        // Exact first-order filter area, projected at the mid-interval yaw.
        const float dx = best_x * dt + (old_vx - best_x) * kVelocityTauS * (1.0f - decay);
        const float dy = best_y * dt + (old_vy - best_y) * kVelocityTauS * (1.0f - decay);
        const float mid_yaw = starting_yaw + delta_yaw * 0.5f;
        const float c = std::cos(mid_yaw), s = std::sin(mid_yaw);
        const float half = delta_yaw * 0.5f;
        const float sinc = std::fabs(half) < 1.0e-4f ?
            1.0f - half * half / 6.0f : std::sin(half) / half;
        status_.x_m += static_cast<double>(c * dx - s * dy) * sinc;
        status_.y_m += static_cast<double>(s * dx + c * dy) * sinc;
        status_.last_integration_us = input.now_us;
        ++status_.integrated_count;
    }
    status_.vx_base_m_s = vx;
    status_.vy_base_m_s = vy;
    const float c = std::cos(status_.yaw_rad), s = std::sin(status_.yaw_rad);
    status_.vx_odom_m_s = c * vx - s * vy;
    status_.vy_odom_m_s = s * vx + c * vy;
    return status_;
}
} // namespace odometry
