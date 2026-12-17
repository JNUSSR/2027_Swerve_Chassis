function [twist_body, heading_reset, field_active, field_pending, field_yaw_ref] = ...
    command_frame_source(twist, yaw, gyro_z, ready, planned_twist, motor_velocity, field_requested, ...
    TranslationLeadTime, SwerveWheelRadius, SwerveGearRatio)
%#codegen
persistent active startup_wait yaw_ref stable_ticks window_yaw
if isempty(active)
    active = false;
    startup_wait = true;
    yaw_ref = yaw;
    stable_ticks = uint16(0);
    window_yaw = yaw;
end
twist_body = zeros(3,1,'single');
heading_reset = false;
if ~ready
    active = false;
    startup_wait = field_requested;
    yaw_ref = yaw;
    stable_ticks = uint16(0);
    window_yaw = yaw;
else
    if ~field_requested
        startup_wait = false;
    end
    if field_requested ~= active
        stopped = all(twist == single(0)) && ...
            hypot(planned_twist(1),planned_twist(2)) <= single(0.02) && ...
            abs(planned_twist(3)) <= single(0.02) && ...
            all(abs(motor_velocity)*SwerveWheelRadius/SwerveGearRatio <= single(0.05)) && ...
            abs(gyro_z) <= single(0.08);
        if stopped
            if stable_ticks == uint16(0)
                window_yaw = yaw;
            end
            excursion = atan2(sin(yaw-window_yaw),cos(yaw-window_yaw));
            if abs(excursion) > single(0.02)
                stable_ticks = uint16(0);
                window_yaw = yaw;
            else
                stable_ticks = min(stable_ticks+uint16(1),uint16(100));
            end
        else
            stable_ticks = uint16(0);
            window_yaw = yaw;
        end
        if stable_ticks >= uint16(100)
            active = field_requested;
            if active
                yaw_ref = yaw;
            end
            startup_wait = false;
            stable_ticks = uint16(0);
            heading_reset = true;
        end
    else
        stable_ticks = uint16(0);
        window_yaw = yaw;
    end
    if ~startup_wait
        twist_body = twist;
        if active
            % Only translation uses predicted heading. Other control uses raw yaw.
            angle = yaw-yaw_ref+gyro_z*TranslationLeadTime;
            c = cos(angle);
            s = sin(angle);
            twist_body(1) = c*twist(1)+s*twist(2);
            twist_body(2) = -s*twist(1)+c*twist(2);
        end
    end
end
field_active = active;
field_pending = field_requested ~= active;
field_yaw_ref = yaw_ref;
end
