#include "ChassisTask.h"
#include "cmsis_os2.h"
#include "main.h"
#include "2_Device/Remote/IBus/ibus_uart.h"
#include "2_Device/BSP/Buzzer/bsp_buzzer.h"
#include "2_Device/BSP/BMI088/bsp_bmi088.h"
#include "2_Device/Motor/Motor_DJI/dvc_motor_dji.h"
#include "2_Device/Motor/Motor_DM/dvc_motor_dm.h"
#include "3_Module/Buzzer/buzzer_alert_controller.h"
#include "3_Module/Chassis/ibus_chassis_control.h"
#include "3_Module/Chassis/swerve_runtime.h"
#include "3_Module/Imu/bmi088_imu_adapter.h"
#include "3_Module/Odometry/swerve_odometry_parameters.h"
#include "1_Middleware/System/Timestamp/sys_timestamp.h"
#if defined(ENABLE_XCP) && ENABLE_XCP
#include "4_Task/ExternalMode/xcp_chassis_bridge.h"
#endif

extern FDCAN_HandleTypeDef hfdcan2;
SwerveController SwerveControl_Obj;
volatile ChassisDebugStatus g_chassis_debug{};
// Sole writer in this translation unit. LiveWatch reads this object directly.
volatile ChassisLocalOdometrySnapshot g_local_odometry_snapshot{};
volatile uint32_t g_local_odometry_reset_request = 0U;

namespace
{
float Clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

// Reuse BSP packing without its automatic Enter / Clear_Error behavior.
class SteeringMotor : public Class_Motor_DM_Normal
{
public:
    void SendControl(float position, float velocity, float kp, float kd)
    {
        Set_Control_Angle(Clamp(position, -12.5f, 12.5f));
        Set_Control_Omega(Clamp(velocity, -45.0f, 45.0f));
        Set_Control_Torque(0.0f);
        Set_K_P(Clamp(kp, 0.0f, 500.0f));
        Set_K_D(Clamp(kd, 0.0f, 5.0f));
        Output();
    }
};

Class_Motor_DJI_C620 drive[4];
SteeringMotor steer[4];
chassis::IbusChassisControl control;
chassis::SwerveRuntime runtime(SwerveControl_Obj);
chassis::Feedback isr_feedback;
chassis::Feedback cycle_feedback;
odometry::LocalOdometry local_odometry;
odometry::Input odometry_input; // Sole task owner, keeps the 2 KB task stack small.
osSemaphoreId_t tick_semaphore = nullptr;
volatile bool initialized = false;
volatile bool overrun = false;
volatile uint32_t tick_sequence = 0;
volatile bool emergency_stop = false;
bool have_cycle = false;
uint32_t previous_sequence = 0;
uint32_t send_phase = 0;
chassis::State previous_state = chassis::State::Disabled;
buzzer::AlertController buzzer_alert;
buzzer::Tone buzzer_tone = buzzer::Tone::Silent;
bool sent_exit = false;
uint32_t last_exit = 0;
bool prepared_dm = false;
uint32_t prepared_at = 0;
uint32_t sent_enter_at = 0;
uint32_t sent_enter_sequence[4]{};

uint32_t ElapsedMicroseconds(uint32_t start, uint32_t end)
{
    const uint32_t cycles = end - start;
    return SystemCoreClock == 0U ? 0U :
        static_cast<uint32_t>((static_cast<uint64_t>(cycles) * 1000000ULL) / SystemCoreClock);
}

void UpdateMaximum(volatile uint32_t &destination, uint32_t value)
{
    if (value > destination) destination = value;
}

template <typename T>
void Publish(volatile T &destination, const T &source)
{
    auto *out = reinterpret_cast<volatile unsigned char *>(&destination);
    const auto *in = reinterpret_cast<const unsigned char *>(&source);
    for (unsigned i = 0; i < sizeof(T); ++i) out[i] = in[i];
}

void UpdateOdometry(const chassis::Feedback &feedback, uint64_t snapshot_time_us)
{
    const uint32_t start = DWT->CYCCNT;
    odometry_input.now_us = snapshot_time_us;
    odometry_input.state = control.GetState();
    odometry_input.ready = runtime.IsHomed() &&
        runtime.GetOutput().Chassis_Output_Bus_ready;
    odometry_input.reset_requested = g_local_odometry_reset_request != 0U;
    if (odometry_input.reset_requested) g_local_odometry_reset_request = 0U;
    for (unsigned i = 0; i < 4; ++i)
    {
        auto &wheel = odometry_input.wheels[i];
        wheel.drive_timestamp_us = feedback.rx_us[i];
        wheel.steer_timestamp_us = feedback.rx_us[i + 4];
        wheel.output_omega_rad_s = feedback.wheel_omega[i];
        wheel.steer_position_rad = feedback.dm_position[i];
        wheel.steer_omega_rad_s = feedback.dm_omega[i];
        wheel.drive_seen = feedback.seen[i];
        wheel.steer_seen = feedback.seen[i + 4] && feedback.dm_status[i] == 1U;
    }
    const auto geometry = odometry::FromModelParameters(odometry::ModelParameters());
    const auto &status = local_odometry.Update(odometry_input, geometry);
    ++g_local_odometry_snapshot.publication_sequence;
    __DMB();
    Publish(g_local_odometry_snapshot.odometry, status);
    Publish(g_local_odometry_snapshot.imu, odometry_input.imu);
    Publish(g_local_odometry_snapshot.wheels, odometry_input.wheels);
    UpdateMaximum(g_local_odometry_snapshot.update_max_us,
                  ElapsedMicroseconds(start, DWT->CYCCNT));
    __DMB();
    ++g_local_odometry_snapshot.publication_sequence;
}

void ApplyBuzzerTone(buzzer::Tone tone)
{
    if (tone == buzzer_tone) return;
    constexpr float kLoudness = 0.5f;
    switch (tone)
    {
    case buzzer::Tone::Fault:
        BSP_Buzzer.Set_Sound(BUZZER_FREQUENCY_E7, kLoudness);
        break;
    case buzzer::Tone::ReadyC6:
        BSP_Buzzer.Set_Sound(BUZZER_FREQUENCY_C6, kLoudness);
        break;
    case buzzer::Tone::ReadyE6:
        BSP_Buzzer.Set_Sound(BUZZER_FREQUENCY_E6, kLoudness);
        break;
    case buzzer::Tone::ReadyG6:
        BSP_Buzzer.Set_Sound(BUZZER_FREQUENCY_G6, kLoudness);
        break;
    case buzzer::Tone::ReadyC7:
        BSP_Buzzer.Set_Sound(BUZZER_FREQUENCY_C7, kLoudness);
        break;
    case buzzer::Tone::Silent:
        BSP_Buzzer.Silence();
        break;
    }
    buzzer_tone = tone;
}

const chassis::Feedback &ReadFeedback()
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    cycle_feedback = isr_feedback;
    __set_PRIMASK(mask);
    return cycle_feedback;
}

void ZeroDrive()
{
    for (auto &motor : drive)
    {
        motor.Set_Target_Torque(0.0f);
        motor.TIM_Calculate_PeriodElapsedCallback();
    }
}

bool ReserveTx(uint32_t frames)
{
    return HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan2) >= frames;
}

void AbortQueuedCommands()
{
    // Never leave pre-fault current / position / Enter frames queued for recovery.
    const uint32_t requests = hfdcan2.Instance->TXBRP;
    if (requests != 0U) (void)HAL_FDCAN_AbortTxRequest(&hfdcan2, requests);
}

void SendDisabled(uint32_t now, bool just_stopped)
{
    ZeroDrive();
    prepared_dm = false;
    if (just_stopped)
    {
        AbortQueuedCommands();
        sent_exit = false; // Retry next cycle if the abort has not freed FIFO yet.
    }
    // Exit is retried even when an individual motor is silent. Never Enter here.
    if ((!sent_exit || just_stopped || now - last_exit >= 20U) && ReserveTx(5))
    {
        for (auto &motor : steer) motor.CAN_Send_Exit();
        sent_exit = true;
        last_exit = now;
    }
}

void SendAcquisition(const chassis::Feedback &feedback, uint32_t now)
{
    ZeroDrive();
    // Stage a zero-gain MIT command before Enter, preventing the last position
    // command from being reused by the driver when the user reenables it.
    if (!prepared_dm)
    {
        if (!ReserveTx(5)) return;
        for (auto &motor : steer) motor.SendControl(0.0f, 0.0f, 0.0f, 0.0f);
        prepared_dm = true;
        prepared_at = now;
        sent_enter_at = now;
        return;
    }
    if (now - prepared_at >= 5U && now - sent_enter_at >= 5U && ReserveTx(5))
    {
        for (unsigned i = 0; i < 4; ++i)
        {
            if (feedback.dm_status[i] == 0 || !feedback.seen[i + 4] ||
                feedback.rx_sequence[i + 4] == sent_enter_sequence[i])
                steer[i].CAN_Send_Enter();
            sent_enter_sequence[i] = feedback.rx_sequence[i + 4];
        }
        sent_enter_at = now;
    }
}

uint64_t ReadImu()
{
    odometry_input.imu = imu::FromBmi088(BSP_BMI088.Get_Attitude());
    return SYS_Timestamp.Get_Now_Microsecond();
}

void ControlCycle()
{
    const uint32_t cycleStart = DWT->CYCCNT;
    const auto &feedback = ReadFeedback();
    const auto remote = IBus_GetSnapshot();
    // Read time after the snapshots: an RX interrupt may advance HAL tick while
    // copying them; subtracting such a newer timestamp would look like a timeout.
    const uint32_t now = HAL_GetTick();
    const auto before = control.GetState();
    // A queued tick is not a license to fast-forward a fixed-step model.
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const uint32_t sequence = tick_sequence;
    const bool missed_tick = overrun || (have_cycle && sequence - previous_sequence > 1U);
    overrun = false;
    __set_PRIMASK(mask);
    have_cycle = true;
    previous_sequence = sequence;
    if (missed_tick) ++g_chassis_debug.tick_overruns;
    if (emergency_stop)
    {
        emergency_stop = false;
        control.Stop(chassis::StopReason::EmergencyStop);
    }
    else if (missed_tick && before != chassis::State::Disabled)
        control.Stop(chassis::StopReason::TimingOverrun);
    else
        control.Update(remote, feedback, now);

    auto state = control.GetState();
    if (state == chassis::State::Acquiring && before != state)
    {
        prepared_dm = false;
        for (unsigned i = 0; i < 4; ++i) sent_enter_sequence[i] = feedback.rx_sequence[i + 4];
    }

    const uint64_t snapshot_time_us = ReadImu();
    chassis::SwerveRuntime::Input input{};
    input.Chassis_Input_Bus_enable = state == chassis::State::Controlling;
    input.Chassis_Input_Bus_field_requested = control.GetCommand().field_requested;
    input.Chassis_Input_Bus_yaw = odometry_input.imu.yaw_rad;
    input.Chassis_Input_Bus_gyro_z = odometry_input.imu.gyro_rad_s.z;
    if (state == chassis::State::Controlling)
        for (unsigned i = 0; i < 3; ++i)
            input.Chassis_Input_Bus_twist[i] = control.GetCommand().twist[i];
    for (unsigned i = 0; i < 4; ++i)
    {
        input.Chassis_Input_Bus_dm_pos[i] = feedback.dm_position[i];
        input.Chassis_Input_Bus_dji_vel[i] =
            feedback.wheel_omega[i] * chassis::kDriveGearRatio;
    }

    const bool drive_feedback_used =
        state == chassis::State::Controlling && runtime.IsHomed();
    const double extmodeTime = SwerveControl_Obj.getRTM()->Timing.taskTime0;
    const uint32_t stepStart = DWT->CYCCNT;
    const bool modelStepOk = runtime.Step(input);
    UpdateMaximum(g_chassis_debug.step_max_us,
                  ElapsedMicroseconds(stepStart, DWT->CYCCNT));
#if defined(ENABLE_XCP) && ENABLE_XCP
    XcpChassisBridge_OnStep(extmodeTime);
#else
    (void)extmodeTime;
#endif
    state = control.GetState();
    if (state == chassis::State::Controlling && !modelStepOk)
    {
        control.Stop(chassis::StopReason::InvalidModelOutput);
        state = control.GetState();
    }

    if (state == chassis::State::Controlling)
    {
        if (!ReserveTx(send_phase % 5U < 4U ? 2U : 1U))
        {
            ++g_chassis_debug.can_tx_failures;
            control.Stop(chassis::StopReason::CanTxFault);
        }
        else
        {
            const auto &output = runtime.GetOutput();
            for (unsigned i = 0; i < 4; ++i)
            {
                drive[i].Set_Target_Torque(Clamp(output.Chassis_Output_Bus_dji_current[i], -10.0f, 10.0f) *
                    chassis::kCurrentScale);
                drive[i].TIM_Calculate_PeriodElapsedCallback();
            }
            // One command per DM every 5 ms. Phases 0..3 send one DM; phase 4 none.
            const unsigned index = send_phase % 5U;
            if (index < 4)
                steer[index].SendControl(output.Chassis_Output_Bus_dm_p_cmd[index],
                    output.Chassis_Output_Bus_dm_v_des[index], output.Chassis_Output_Bus_dm_kp[index],
                    output.Chassis_Output_Bus_dm_kd[index]);
        }
    }
    state = control.GetState();
    if (state == chassis::State::Disabled)
        SendDisabled(now, previous_state != state);
    else if (state == chassis::State::Acquiring)
        SendAcquisition(feedback, now);

    // Sole owner of CAN2 current transmission: 1 kHz, including while disabled.
    if (CAN_Transmit_Data(&hfdcan2, 0x200, CAN2_0x200_Tx_Data, 8) != HAL_OK)
    {
        ++g_chassis_debug.can_tx_failures;
        control.Stop(chassis::StopReason::CanTxFault);
        SendDisabled(now, true);
    }
    const bool model_active = control.GetState() == chassis::State::Controlling;
    g_chassis_debug.state = model_active ? (runtime.IsHomed() ? 3U : 2U) :
        static_cast<uint32_t>(control.GetState());
    g_chassis_debug.stop_reason = static_cast<uint32_t>(control.GetStopReason());
    g_chassis_debug.enable_count = control.GetEnableCount();
    g_chassis_debug.ibus_frame_count = remote.frame_count;
    g_chassis_debug.swa = remote.channels[6];
    g_chassis_debug.gear = control.GetCommand().gear;
    g_chassis_debug.saw_off = control.SawOff();
    for (unsigned i = 0; i < 8; ++i)
        g_chassis_debug.motor_age_ms[i] = feedback.seen[i] ? now - feedback.rx_ms[i] : UINT32_MAX;
    for (unsigned i = 0; i < 3; ++i) g_chassis_debug.twist[i] = control.GetCommand().twist[i];
    for (unsigned i = 0; i < 4; ++i)
    {
        g_chassis_debug.dm_status[i] = feedback.dm_status[i];
        g_chassis_debug.dm_position[i] = feedback.dm_position[i];
        g_chassis_debug.bsp_wheel_omega[i] = feedback.wheel_omega[i];
        g_chassis_debug.model_motor_omega[i] = model_active && drive_feedback_used ?
            feedback.wheel_omega[i] * chassis::kDriveGearRatio : 0.0f;
        g_chassis_debug.drive_current_a[i] = model_active ? runtime.GetOutput().Chassis_Output_Bus_dji_current[i] : 0.0f;
        g_chassis_debug.dm_target[i] = model_active ? runtime.GetOutput().Chassis_Output_Bus_dm_p_cmd[i] : feedback.dm_position[i];
    }
    buzzer::Input buzzer_input{};
    buzzer_input.now_ms = now;
    buzzer_input.state = control.GetState();
    buzzer_input.stop_reason = control.GetStopReason();
    buzzer_input.ready = buzzer_input.state == chassis::State::Controlling &&
        runtime.IsHomed() && runtime.GetOutput().Chassis_Output_Bus_ready;
    const auto &command = control.GetCommand();
    buzzer_input.remote_valid = command.valid;
    buzzer_input.switch_on = command.switch_on;
    buzzer_input.switch_off = command.switch_off;
    buzzer_input.neutral = command.neutral;
    ApplyBuzzerTone(buzzer_alert.Update(buzzer_input));
    // Observe the final state, including a fault from this cycle's CAN send.
    UpdateOdometry(feedback, snapshot_time_us);
    previous_state = control.GetState();
    ++send_phase;
    UpdateMaximum(g_chassis_debug.cycle_max_us,
                  ElapsedMicroseconds(cycleStart, DWT->CYCCNT));
}
} // namespace

void Chassis_CAN_Rx_Dispatch(FDCAN_HandleTypeDef *hfdcan, FDCAN_RxHeaderTypeDef &header, uint8_t *buffer)
{
    if (!initialized || hfdcan != &hfdcan2 || buffer == nullptr || header.IdType != FDCAN_STANDARD_ID ||
        header.RxFrameType != FDCAN_DATA_FRAME || header.DataLength != FDCAN_DLC_BYTES_8) return;
    unsigned index;
    const uint64_t rx_time_us = SYS_Timestamp.Get_Now_Microsecond();
    if (header.Identifier >= 0x201U && header.Identifier <= 0x204U)
    {
        index = header.Identifier - 0x201U;
        drive[index].CAN_RxCpltCallback();
        isr_feedback.wheel_omega[index] = drive[index].Get_Now_Omega();
    }
    else if (header.Identifier >= 5U && header.Identifier <= 8U)
    {
        index = header.Identifier - 5U;
        if ((buffer[0] & 0x0fU) != header.Identifier) return;
        steer[index].CAN_RxCpltCallback();
        isr_feedback.dm_position[index] = steer[index].Get_Now_Angle();
        isr_feedback.dm_omega[index] = steer[index].Get_Now_Omega();
        isr_feedback.dm_status[index] = static_cast<uint8_t>(steer[index].Get_Control_Status());
        index += 4;
    }
    else return;
    isr_feedback.rx_ms[index] = HAL_GetTick();
    isr_feedback.rx_us[index] = rx_time_us;
    ++isr_feedback.rx_sequence[index];
    isr_feedback.seen[index] = true;
}

bool Chassis_ReadLocalOdometry(ChassisLocalOdometrySnapshot *snapshot)
{
    if (snapshot == nullptr) return false;
    const uint32_t before = g_local_odometry_snapshot.publication_sequence;
    if ((before & 1U) != 0U) return false;
    __DMB();
    auto *out = reinterpret_cast<unsigned char *>(snapshot);
    const auto *in = reinterpret_cast<const volatile unsigned char *>(&g_local_odometry_snapshot);
    for (unsigned i = 0; i < sizeof(*snapshot); ++i) out[i] = in[i];
    __DMB();
    return before == g_local_odometry_snapshot.publication_sequence &&
        snapshot->odometry.timestamp_us != 0U;
}

void Chassis_Task_Init(void)
{
    if (initialized) return;
    buzzer_alert.Reset();
    buzzer_tone = buzzer::Tone::Silent;
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    tick_semaphore = osSemaphoreNew(1, 0, nullptr);
    if (tick_semaphore == nullptr) { Error_Handler(); return; }
    for (unsigned i = 0; i < 4; ++i)
    {
        drive[i].Init(&hfdcan2, static_cast<Enum_Motor_DJI_ID>(Motor_DJI_ID_0x201 + i),
            Motor_DJI_Control_Method_TORQUE, chassis::kDriveGearRatio);
        steer[i].Init(&hfdcan2, static_cast<uint8_t>(5 + i), static_cast<uint8_t>(5 + i),
            Motor_DM_Control_Method_NORMAL_MIT, 12.5f, 45.0f, 3.0f, 0.0f);
    }
    runtime.Initialize();
    ZeroDrive();
#if defined(ENABLE_XCP) && ENABLE_XCP
    XcpChassisBridge_Start(SwerveControl_Obj);
#endif
    initialized = true;
}

void Chassis_Task_1ms_Notify(void)
{
    if (initialized)
    {
        ++tick_sequence;
        if (osSemaphoreRelease(tick_semaphore) != osOK) overrun = true;
    }
}

void Chassis_Task_StopImmediate(void) { emergency_stop = true; }
// iBUS is the sole command source. Legacy callers cannot bypass the enable gate.
void Chassis_Speed_Limit(float *vx, float *vy, float *vw)
{
    float twist[3] = {vx ? *vx : 0.0f, vy ? *vy : 0.0f, vw ? *vw : 0.0f};
    chassis::LimitTwist(twist, 2);
    if (vx) *vx = twist[0];
    if (vy) *vy = twist[1];
    if (vw) *vw = twist[2];
}

void Chassis_Task(void *argument)
{
    (void)argument;
    Chassis_Task_Init();
    for (;;)
    {
        if (osSemaphoreAcquire(tick_semaphore, osWaitForever) != osOK) { Error_Handler(); return; }
        ControlCycle();
    }
}
