//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.cpp
//
// Code generated for Simulink model 'SwerveControl'.
//
// Model version                  : 1.27
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Wed Dec 16 19:03:12 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex-M
// Code generation objectives:
//    1. Execution efficiency
//    2. RAM efficiency
// Validation result: Not run
//
#include "SwerveControl.h"
#include <cmath>
#include "SwerveControl_private.h"
#include <stdbool.h>
#include <stdint.h>
#include "cmath"
#include "rt_defines.h"

float rt_hypotf_snf(float u0, float u1)
{
  float a;
  float b;
  float y;
  a = std::abs(u0);
  b = std::abs(u1);
  if (a < b) {
    a /= b;
    y = std::sqrt(a * a + 1.0F) * b;
  } else if (a > b) {
    b /= a;
    y = std::sqrt(b * b + 1.0F) * a;
  } else if (std::isnan(b)) {
    y = (rtNaNF);
  } else {
    y = a * 1.41421354F;
  }

  return y;
}

float rt_atan2f_snf(float u0, float u1)
{
  float y;
  if (static_cast<bool>(std::isnan(u0) | std::isnan(u1))) {
    y = (rtNaNF);
  } else if (static_cast<bool>(std::isinf(u0) & std::isinf(u1))) {
    int32_t tmp;
    int32_t tmp_0;
    if (u0 > 0.0F) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0F) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = std::atan2(static_cast<float>(tmp), static_cast<float>(tmp_0));
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = std::atan2(u0, u1);
  }

  return y;
}

// Model step function
void SwerveController::step()
{
  float best_continuity;
  float continuity;
  float cost;
  float mode;
  float rtb_Diff_idx_1;
  float rtb_Subtract;
  float rtb_Subtract_a;
  float rtb_Subtract_g;
  float rtb_Subtract_jp;
  int32_t b_step;
  int32_t c_step;
  int32_t q0;
  uint32_t qY;
  bool exitg1;
  bool tied;

  // Reset subsysRan breadcrumbs
  srClearBC(SwerveControl_DW.Chassis_Control_Enabled_SubsysR);

  // Outputs for Enabled SubSystem: '<Root>/Chassis_Control_Enabled' incorporates:
  //   EnablePort: '<S1>/Chassis_Input_Bus1'

  // Inport generated from: '<Root>/In Bus Element3'
  if (SwerveControl_U.Chassis_Input_Bus_enable) {
    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.Chassis_Control_Enabled_MODE) ^ 1))
    {
      // InitializeConditions for UnitDelay: '<S74>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[0] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S85>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[0] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S96>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[0] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S107>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S74>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[1] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S85>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[1] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S96>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[1] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S107>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S66>/UD'
      //
      //  Block description for '<S66>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[0] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[0] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S66>/UD'
      //
      //  Block description for '<S66>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[1] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[1] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S66>/UD'
      //
      //  Block description for '<S66>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[2] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[2] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S66>/UD'
      //
      //  Block description for '<S66>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[3] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[3] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for Delay: '<S100>/Delay'
      SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S89>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[0] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S78>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[0] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S67>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[0] =
        SwerveControl_P.Delay_InitialCondition_d;

      // InitializeConditions for Delay: '<S100>/Delay'
      SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S89>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[1] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S78>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[1] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S67>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[1] =
        SwerveControl_P.Delay_InitialCondition_d;

      // SystemReset for MATLAB Function: '<S2>/Heading_StateMachine'
      SwerveControl_DW.yaw_latch_not_empty = false;
      SwerveControl_DW.settle_ticks = 0U;

      // SystemReset for MATLAB Function: '<S3>/Swerve Control'
      SwerveControl_DW.position_not_empty = false;
      SwerveControl_DW.Chassis_Control_Enabled_MODE = true;
    }

    // Sum: '<S74>/Subtract' incorporates:
    //   Gain: '<S74>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S74>/Unit Delay'

    rtb_Subtract = SwerveControl_U.Chassis_Input_Bus_dji_vel[0] -
      (SwerveControl_P.Gain_Gain[0] * SwerveControl_DW.UnitDelay_DSTATE[0] +
       SwerveControl_P.Gain_Gain[1] * SwerveControl_DW.UnitDelay_DSTATE[1]);

    // Sum: '<S74>/Add' incorporates:
    //   Gain: '<S74>/Gain1'
    //   UnitDelay: '<S74>/Unit Delay'

    SwerveControl_B.xhat[0] = SwerveControl_P.Gain1_Gain[0] * rtb_Subtract +
      SwerveControl_DW.UnitDelay_DSTATE[0];
    SwerveControl_B.xhat[1] = SwerveControl_P.Gain1_Gain[1] * rtb_Subtract +
      SwerveControl_DW.UnitDelay_DSTATE[1];

    // Sum: '<S85>/Subtract' incorporates:
    //   Gain: '<S85>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S85>/Unit Delay'

    rtb_Subtract_jp = SwerveControl_U.Chassis_Input_Bus_dji_vel[1] -
      (SwerveControl_P.Gain_Gain_e[0] * SwerveControl_DW.UnitDelay_DSTATE_p[0] +
       SwerveControl_P.Gain_Gain_e[1] * SwerveControl_DW.UnitDelay_DSTATE_p[1]);

    // Sum: '<S85>/Add' incorporates:
    //   Gain: '<S85>/Gain1'
    //   UnitDelay: '<S85>/Unit Delay'

    SwerveControl_B.xhat_h[0] = SwerveControl_P.Gain1_Gain_a[0] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[0];
    SwerveControl_B.xhat_h[1] = SwerveControl_P.Gain1_Gain_a[1] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[1];

    // Sum: '<S96>/Subtract' incorporates:
    //   Gain: '<S96>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S96>/Unit Delay'

    rtb_Subtract_g = SwerveControl_U.Chassis_Input_Bus_dji_vel[2] -
      (SwerveControl_P.Gain_Gain_o[0] * SwerveControl_DW.UnitDelay_DSTATE_m[0] +
       SwerveControl_P.Gain_Gain_o[1] * SwerveControl_DW.UnitDelay_DSTATE_m[1]);

    // Sum: '<S96>/Add' incorporates:
    //   Gain: '<S96>/Gain1'
    //   UnitDelay: '<S96>/Unit Delay'

    SwerveControl_B.xhat_b[0] = SwerveControl_P.Gain1_Gain_k[0] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[0];
    SwerveControl_B.xhat_b[1] = SwerveControl_P.Gain1_Gain_k[1] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[1];

    // Sum: '<S107>/Subtract' incorporates:
    //   Gain: '<S107>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S107>/Unit Delay'

    rtb_Subtract_a = SwerveControl_U.Chassis_Input_Bus_dji_vel[3] -
      (SwerveControl_P.Gain_Gain_c[0] * SwerveControl_DW.UnitDelay_DSTATE_mk[0]
       + SwerveControl_P.Gain_Gain_c[1] * SwerveControl_DW.UnitDelay_DSTATE_mk[1]);

    // Sum: '<S107>/Add' incorporates:
    //   Gain: '<S107>/Gain1'
    //   UnitDelay: '<S107>/Unit Delay'

    mode = SwerveControl_P.Gain1_Gain_aw[0] * rtb_Subtract_a +
      SwerveControl_DW.UnitDelay_DSTATE_mk[0];
    SwerveControl_B.xhat_l[0] = mode;

    // SignalConversion generated from: '<S4>/Mux1'
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[0] = SwerveControl_B.xhat[0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[2] = SwerveControl_B.xhat_h
      [0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[4] = SwerveControl_B.xhat_b
      [0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[6] = mode;

    // Sum: '<S107>/Add' incorporates:
    //   Gain: '<S107>/Gain1'
    //   UnitDelay: '<S107>/Unit Delay'

    mode = SwerveControl_P.Gain1_Gain_aw[1] * rtb_Subtract_a +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1];
    SwerveControl_B.xhat_l[1] = mode;

    // SignalConversion generated from: '<S4>/Mux1'
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[1] = SwerveControl_B.xhat[1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[3] = SwerveControl_B.xhat_h
      [1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[5] = SwerveControl_B.xhat_b
      [1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[7] = mode;

    // MATLAB Function: '<S2>/Heading_StateMachine' incorporates:
    //   Inport generated from: '<Root>/In Bus Element5'
    //   Inport generated from: '<Root>/In Bus Element'
    //   Inport generated from: '<Root>/In Bus Element4'

    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.yaw_latch_not_empty) ^ 1)) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.yaw_latch_not_empty = true;
    }

    if (std::abs(SwerveControl_U.Chassis_Input_Bus_twist[2]) > 0.001F) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.settle_ticks = 600U;
      mode = 1.0F;
      SwerveControl_B.speed = 0.0F;
    } else if (SwerveControl_DW.settle_ticks > 0) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      if (std::abs(SwerveControl_U.Chassis_Input_Bus_gyro_z) <= 0.05F) {
        if (SwerveControl_DW.settle_ticks <= 550) {
          SwerveControl_DW.settle_ticks = 0U;
        } else {
          SwerveControl_B.k = static_cast<int32_t>(SwerveControl_DW.settle_ticks
            -
            /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/
            /*MW:OvSatOk*/ 1U);
          if (static_cast<int32_t>(SwerveControl_DW.settle_ticks - 1U) >
              SwerveControl_DW.settle_ticks) {
            SwerveControl_B.k = 0;
          }

          SwerveControl_DW.settle_ticks = static_cast<uint16_t>
            (SwerveControl_B.k);
        }
      } else {
        SwerveControl_B.k = static_cast<int32_t>(SwerveControl_DW.settle_ticks -
          1U);
        if (static_cast<int32_t>(SwerveControl_DW.settle_ticks - 1U) >
            SwerveControl_DW.settle_ticks) {
          SwerveControl_B.k = 0;
        }

        SwerveControl_DW.settle_ticks = static_cast<uint16_t>(SwerveControl_B.k);
      }

      mode = 2.0F;
      SwerveControl_B.speed = 0.0F;
    } else if (SwerveControl_U.Chassis_Input_Bus_twist[0] *
               SwerveControl_U.Chassis_Input_Bus_twist[0] +
               SwerveControl_U.Chassis_Input_Bus_twist[1] *
               SwerveControl_U.Chassis_Input_Bus_twist[1] <= 2.5E-5F) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      mode = 2.0F;
      SwerveControl_B.speed = 0.0F;
    } else {
      mode = 3.0F;
      SwerveControl_B.speed = SwerveControl_DW.yaw_latch -
        SwerveControl_U.Chassis_Input_Bus_yaw;
      if (SwerveControl_B.speed > 3.14159274F) {
        SwerveControl_B.speed -= 6.28318548F;
      } else if (SwerveControl_B.speed < -3.14159274F) {
        SwerveControl_B.speed += 6.28318548F;
      }
    }

    SwerveControl_B.target_yaw = SwerveControl_DW.yaw_latch;

    // MultiPortSwitch: '<S2>/Mode_Wz_Switch' incorporates:
    //   Constant: '<S2>/Constant'
    //   Inport generated from: '<Root>/In Bus Element'

    switch (static_cast<int32_t>(mode)) {
     case 1:
      mode = SwerveControl_U.Chassis_Input_Bus_twist[2];
      break;

     case 2:
      mode = SwerveControl_P.Constant_Value;
      break;

     default:
      // DeadZone: '<S2>/Dead Zone' incorporates:
      //   MATLAB Function: '<S2>/Heading_StateMachine'

      if (SwerveControl_B.speed > SwerveControl_P.DeadZone_End) {
        SwerveControl_B.vy = SwerveControl_B.speed -
          SwerveControl_P.DeadZone_End;
      } else if (SwerveControl_B.speed >= SwerveControl_P.DeadZone_Start) {
        SwerveControl_B.vy = 0.0F;
      } else {
        SwerveControl_B.vy = SwerveControl_B.speed -
          SwerveControl_P.DeadZone_Start;
      }

      // Gain: '<S46>/Proportional Gain' incorporates:
      //   DeadZone: '<S2>/Dead Zone'

      mode = SwerveControl_P.PIDController_P * SwerveControl_B.vy;

      // Saturate: '<S48>/Saturation'
      if (mode > SwerveControl_P.PIDController_UpperSaturationLi) {
        mode = SwerveControl_P.PIDController_UpperSaturationLi;
      } else if (mode < SwerveControl_P.PIDController_LowerSaturationLi) {
        mode = SwerveControl_P.PIDController_LowerSaturationLi;
      }

      // End of Saturate: '<S48>/Saturation'
      break;
    }

    // End of MultiPortSwitch: '<S2>/Mode_Wz_Switch'

    // MATLAB Function: '<S3>/Swerve Control' incorporates:
    //   Assignment: '<S2>/Assignment'
    //   Inport generated from: '<Root>/In Bus Element1'
    //   Inport generated from: '<Root>/In Bus Element'
    //   SignalConversion generated from: '<S2>/Assignment'

    SwerveControl_B.dm_kp[0] = SwerveControl_P.u_Swerve_Kinematics_SteerKp;
    SwerveControl_B.dm_kd[0] = SwerveControl_P.u_Swerve_Kinematics_SteerKd;
    SwerveControl_B.dm_kp[1] = SwerveControl_P.u_Swerve_Kinematics_SteerKp;
    SwerveControl_B.dm_kd[1] = SwerveControl_P.u_Swerve_Kinematics_SteerKd;
    SwerveControl_B.dm_kp[2] = SwerveControl_P.u_Swerve_Kinematics_SteerKp;
    SwerveControl_B.dm_kd[2] = SwerveControl_P.u_Swerve_Kinematics_SteerKd;
    SwerveControl_B.dm_kp[3] = SwerveControl_P.u_Swerve_Kinematics_SteerKp;
    SwerveControl_B.dm_kd[3] = SwerveControl_P.u_Swerve_Kinematics_SteerKd;
    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.position_not_empty) ^ 1)) {
      SwerveControl_DW.position_not_empty = true;
      SwerveControl_DW.homed = false;
      SwerveControl_DW.dwell = 0U;
      SwerveControl_DW.position[0] = SwerveControl_U.Chassis_Input_Bus_dm_pos[0];
      SwerveControl_DW.target[0] = 0.0F;
      SwerveControl_DW.holding[0] = true;
      SwerveControl_DW.drive[0] = 0.0F;
      SwerveControl_B.raw_command[0] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [0];
      SwerveControl_B.steer_ff[0] = 0.0F;
      SwerveControl_B.theta_actual[0] = 0.0F;
      SwerveControl_DW.position[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos[1];
      SwerveControl_DW.target[1] = 0.0F;
      SwerveControl_DW.holding[1] = true;
      SwerveControl_DW.drive[1] = 0.0F;
      SwerveControl_B.raw_command[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [1];
      SwerveControl_B.steer_ff[1] = 0.0F;
      SwerveControl_B.theta_actual[1] = 0.0F;
      SwerveControl_DW.position[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos[2];
      SwerveControl_DW.target[2] = 0.0F;
      SwerveControl_DW.holding[2] = true;
      SwerveControl_DW.drive[2] = 0.0F;
      SwerveControl_B.raw_command[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [2];
      SwerveControl_B.steer_ff[2] = 0.0F;
      SwerveControl_B.theta_actual[2] = 0.0F;
      SwerveControl_DW.position[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos[3];
      SwerveControl_DW.target[3] = 0.0F;
      SwerveControl_DW.holding[3] = true;
      SwerveControl_DW.drive[3] = 0.0F;
      SwerveControl_B.raw_command[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [3];
      SwerveControl_B.steer_ff[3] = 0.0F;
      SwerveControl_B.theta_actual[3] = 0.0F;
      SwerveControl_B.ready = false;
    } else {
      SwerveControl_B.steer_ff[0] = SwerveControl_DW.position[0];
      SwerveControl_B.theta_actual[0] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[0] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOff[0]);
      SwerveControl_B.steer_ff[1] = SwerveControl_DW.position[1];
      SwerveControl_B.theta_actual[1] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[1] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOff[1]);
      SwerveControl_B.steer_ff[2] = SwerveControl_DW.position[2];
      SwerveControl_B.theta_actual[2] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[2] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOff[2]);
      SwerveControl_B.steer_ff[3] = SwerveControl_DW.position[3];
      SwerveControl_B.theta_actual[3] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[3] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOff[3]);
      if (static_cast<bool>(static_cast<int32_t>(SwerveControl_DW.homed) ^ 1)) {
        mode = SwerveControl_P.u_Swerve_Kinematics_HomeRate * 0.001F;
        SwerveControl_B.speed = SwerveControl_P.u_Swerve_Kinematics_SteeringOff
          [0] - SwerveControl_DW.position[0];
        if (std::abs(SwerveControl_B.speed) <= mode) {
          SwerveControl_DW.position[0] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[0];
        } else {
          if (std::isnan(SwerveControl_B.speed)) {
            SwerveControl_B.vy = (rtNaNF);
          } else if (SwerveControl_B.speed < 0.0F) {
            SwerveControl_B.vy = -1.0F;
          } else {
            SwerveControl_B.vy = (SwerveControl_B.speed > 0.0F);
          }

          SwerveControl_DW.position[0] += SwerveControl_B.vy * mode;
        }

        SwerveControl_B.speed = SwerveControl_P.u_Swerve_Kinematics_SteeringOff
          [1] - SwerveControl_DW.position[1];
        if (std::abs(SwerveControl_B.speed) <= mode) {
          SwerveControl_DW.position[1] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[1];
        } else {
          if (std::isnan(SwerveControl_B.speed)) {
            SwerveControl_B.vy = (rtNaNF);
          } else if (SwerveControl_B.speed < 0.0F) {
            SwerveControl_B.vy = -1.0F;
          } else {
            SwerveControl_B.vy = (SwerveControl_B.speed > 0.0F);
          }

          SwerveControl_DW.position[1] += SwerveControl_B.vy * mode;
        }

        SwerveControl_B.speed = SwerveControl_P.u_Swerve_Kinematics_SteeringOff
          [2] - SwerveControl_DW.position[2];
        if (std::abs(SwerveControl_B.speed) <= mode) {
          SwerveControl_DW.position[2] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[2];
        } else {
          if (std::isnan(SwerveControl_B.speed)) {
            SwerveControl_B.vy = (rtNaNF);
          } else if (SwerveControl_B.speed < 0.0F) {
            SwerveControl_B.vy = -1.0F;
          } else {
            SwerveControl_B.vy = (SwerveControl_B.speed > 0.0F);
          }

          SwerveControl_DW.position[2] += SwerveControl_B.vy * mode;
        }

        SwerveControl_B.speed = SwerveControl_P.u_Swerve_Kinematics_SteeringOff
          [3] - SwerveControl_DW.position[3];
        if (std::abs(SwerveControl_B.speed) <= mode) {
          SwerveControl_DW.position[3] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[3];
        } else {
          if (std::isnan(SwerveControl_B.speed)) {
            SwerveControl_B.vy = (rtNaNF);
          } else if (SwerveControl_B.speed < 0.0F) {
            SwerveControl_B.vy = -1.0F;
          } else {
            SwerveControl_B.vy = (SwerveControl_B.speed > 0.0F);
          }

          SwerveControl_DW.position[3] += SwerveControl_B.vy * mode;
        }

        tied = true;
        SwerveControl_B.k = 0;
        exitg1 = false;
        while ((!exitg1) && (SwerveControl_B.k < 4)) {
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.position[SwerveControl_B.k] ==
                SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.k])
                                ^ 1)) {
            tied = false;
            exitg1 = true;
          } else {
            SwerveControl_B.k++;
          }
        }

        if (tied) {
          SwerveControl_B.y[0] = std::abs(SwerveControl_B.theta_actual[0]);
          SwerveControl_B.y[1] = std::abs(SwerveControl_B.theta_actual[1]);
          SwerveControl_B.y[2] = std::abs(SwerveControl_B.theta_actual[2]);
          SwerveControl_B.y[3] = std::abs(SwerveControl_B.theta_actual[3]);
          SwerveControl_B.k = 0;
          exitg1 = false;
          while ((!exitg1) && (SwerveControl_B.k < 4)) {
            if (static_cast<bool>(static_cast<int32_t>
                                  (SwerveControl_B.y[SwerveControl_B.k] <=
                                   SwerveControl_P.u_Swerve_Kinematics_HomeToleran)
                                  ^ 1)) {
              tied = false;
              exitg1 = true;
            } else {
              SwerveControl_B.k++;
            }
          }

          if (tied) {
            qY = SwerveControl_DW.dwell + /*MW:OvSatOk*/ 1U;
            if (SwerveControl_DW.dwell + 1U < SwerveControl_DW.dwell) {
              qY = UINT32_MAX;
            }

            SwerveControl_DW.dwell = qY;
          } else {
            SwerveControl_DW.dwell = 0U;
          }
        } else {
          SwerveControl_DW.dwell = 0U;
        }

        SwerveControl_B.vy = std::fmax(1.0F, std::ceil
          (SwerveControl_P.u_Swerve_Kinematics_HomeDwellTi / 0.001F));
        if (SwerveControl_B.vy < 4.2949673E+9F) {
          qY = static_cast<uint32_t>(SwerveControl_B.vy);
        } else {
          qY = UINT32_MAX;
        }

        SwerveControl_DW.homed = (SwerveControl_DW.dwell >= qY);
        SwerveControl_DW.drive[0] = 0.0F;
        SwerveControl_DW.drive[1] = 0.0F;
        SwerveControl_DW.drive[2] = 0.0F;
        SwerveControl_DW.drive[3] = 0.0F;
      } else {
        SwerveControl_B.x[0] = SwerveControl_P.u_Swerve_Kinematics_ChassisLeng /
          2.0F;
        SwerveControl_B.x[1] = SwerveControl_P.u_Swerve_Kinematics_ChassisLeng /
          2.0F;
        SwerveControl_B.speed = -SwerveControl_P.u_Swerve_Kinematics_ChassisLeng
          / 2.0F;
        SwerveControl_B.x[2] = SwerveControl_B.speed;
        SwerveControl_B.x[3] = SwerveControl_B.speed;
        SwerveControl_B.y[0] = SwerveControl_P.u_Swerve_Kinematics_ChassisWidt /
          2.0F;
        SwerveControl_B.speed = -SwerveControl_P.u_Swerve_Kinematics_ChassisWidt
          / 2.0F;
        SwerveControl_B.y[1] = SwerveControl_B.speed;
        SwerveControl_B.y[2] = SwerveControl_B.speed;
        SwerveControl_B.y[3] = SwerveControl_P.u_Swerve_Kinematics_ChassisWidt /
          2.0F;
        for (SwerveControl_B.b_i = 0; SwerveControl_B.b_i < 4;
             SwerveControl_B.b_i++) {
          SwerveControl_B.vx = SwerveControl_U.Chassis_Input_Bus_twist[0] - mode
            * SwerveControl_B.y[SwerveControl_B.b_i];
          SwerveControl_B.vy = mode * SwerveControl_B.x[SwerveControl_B.b_i] +
            SwerveControl_U.Chassis_Input_Bus_twist[1];
          SwerveControl_B.speed = rt_hypotf_snf(SwerveControl_B.vx,
            SwerveControl_B.vy);
          if (SwerveControl_B.speed <= 0.01F) {
            SwerveControl_DW.holding[SwerveControl_B.b_i] = true;
          } else if (SwerveControl_B.speed >= 0.02F) {
            SwerveControl_DW.holding[SwerveControl_B.b_i] = false;
          }

          SwerveControl_B.error = 0.0F;
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.holding[SwerveControl_B.b_i]) ^
                                1)) {
            SwerveControl_B.error = rt_atan2f_snf(SwerveControl_B.vy,
              SwerveControl_B.vx);
            SwerveControl_B.vy =
              SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i];
            SwerveControl_B.vx = SwerveControl_B.vy -
              SwerveControl_DW.position[SwerveControl_B.b_i];
            rtb_Diff_idx_1 = SwerveControl_DW.target[SwerveControl_B.b_i];
            SwerveControl_B.vy = std::round((SwerveControl_B.vy -
              SwerveControl_B.error) / 3.14159274F);
            if (SwerveControl_B.vy < 2.14748365E+9F) {
              if (SwerveControl_B.vy >= -2.14748365E+9F) {
                q0 = static_cast<int32_t>(SwerveControl_B.vy);
              } else {
                q0 = INT32_MIN;
              }
            } else {
              q0 = INT32_MAX;
            }

            SwerveControl_B.vy = 0.0F;
            SwerveControl_B.continuing_k = 0;
            SwerveControl_B.continuity_cost = (rtInfF);
            for (b_step = 0; b_step < 11; b_step++) {
              if (static_cast<bool>((b_step - 5 < INT32_MIN - q0) & (q0 < 0))) {
                SwerveControl_B.k = INT32_MIN;
              } else if (static_cast<bool>((b_step - 5 > INT32_MAX - q0) & (q0 >
                0))) {
                SwerveControl_B.k = INT32_MAX;
              } else {
                SwerveControl_B.k = (b_step + q0) - 5;
              }

              SwerveControl_B.candidate = static_cast<float>(SwerveControl_B.k) *
                3.14159274F + SwerveControl_B.error;
              SwerveControl_B.distance = std::abs(SwerveControl_B.candidate -
                rtb_Diff_idx_1);
              if ((SwerveControl_B.distance < SwerveControl_B.continuity_cost -
                   1.0E-6F) || ((std::abs(SwerveControl_B.distance -
                     SwerveControl_B.continuity_cost) <= 1.0E-6F) && (std::abs
                    (SwerveControl_B.candidate) < std::abs(SwerveControl_B.vy))))
              {
                SwerveControl_B.vy = SwerveControl_B.candidate;
                SwerveControl_B.continuing_k = SwerveControl_B.k;
                SwerveControl_B.continuity_cost = SwerveControl_B.distance;
              }
            }

            SwerveControl_B.continuity_cost = 0.0F;
            b_step = 0;
            SwerveControl_B.distance = (rtInfF);
            best_continuity = (rtInfF);
            for (c_step = 0; c_step < 11; c_step++) {
              if (static_cast<bool>((c_step - 5 < INT32_MIN - q0) & (q0 < 0))) {
                SwerveControl_B.k = INT32_MIN;
              } else if (static_cast<bool>((c_step - 5 > INT32_MAX - q0) & (q0 >
                0))) {
                SwerveControl_B.k = INT32_MAX;
              } else {
                SwerveControl_B.k = (c_step + q0) - 5;
              }

              SwerveControl_B.candidate = static_cast<float>(SwerveControl_B.k) *
                3.14159274F + SwerveControl_B.error;
              if (static_cast<bool>(static_cast<int32_t>(std::abs
                    (SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i]
                     - SwerveControl_B.candidate) > 11.0F) ^ 1)) {
                cost = std::abs(SwerveControl_B.candidate - SwerveControl_B.vx);
                continuity = std::abs(SwerveControl_B.candidate - rtb_Diff_idx_1);
                tied = (std::abs(cost - SwerveControl_B.distance) <= 1.0E-6F);
                if ((static_cast<bool>((continuity < best_continuity - 1.0E-6F)
                                       & tied) | (cost <
                      SwerveControl_B.distance - 1.0E-6F)) || (tied && (std::abs
                      (continuity - best_continuity) <= 1.0E-6F) && (std::abs
                      (SwerveControl_B.candidate) < std::abs
                      (SwerveControl_B.continuity_cost)))) {
                  SwerveControl_B.continuity_cost = SwerveControl_B.candidate;
                  b_step = SwerveControl_B.k;
                  SwerveControl_B.distance = cost;
                  best_continuity = continuity;
                }
              }
            }

            if ((std::abs
                 (SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i]
                  - SwerveControl_B.vy) <= 11.0F) && (std::abs
                 (SwerveControl_B.vy - SwerveControl_B.vx) -
                 SwerveControl_B.distance < 0.0872664601F)) {
              SwerveControl_B.continuity_cost = SwerveControl_B.vy;
              b_step = SwerveControl_B.continuing_k;
            }

            SwerveControl_B.k = 1;
            if (b_step - ((b_step >> 1) << 1) != 0) {
              SwerveControl_B.k = -1;
            }

            SwerveControl_DW.target[SwerveControl_B.b_i] =
              SwerveControl_B.continuity_cost;
            SwerveControl_B.error = std::abs(SwerveControl_B.continuity_cost -
              SwerveControl_B.theta_actual[SwerveControl_B.b_i]);
            if (SwerveControl_B.error <= 0.0872664601F) {
              SwerveControl_B.error = 1.0F;
            } else if (SwerveControl_B.error >= 1.57079637F) {
              SwerveControl_B.error = 0.0F;
            } else {
              SwerveControl_B.error = std::cos((SwerveControl_B.error -
                0.0872664601F) / 1.48352993F * 1.57079637F);
            }

            SwerveControl_B.error = std::fmin(std::fmax(SwerveControl_B.speed *
              static_cast<float>(SwerveControl_B.k) * SwerveControl_B.error *
              SwerveControl_P.u_Swerve_Kinematics_GearRatio /
              SwerveControl_P.u_Swerve_Kinematics_WheelRadius,
              -SwerveControl_P.u_Swerve_Kinematics_DriveMaxSpe),
              SwerveControl_P.u_Swerve_Kinematics_DriveMaxSpe);
          }

          SwerveControl_B.speed =
            SwerveControl_P.u_Swerve_Kinematics_DriveAccele * 0.001F;
          SwerveControl_B.vx = SwerveControl_DW.drive[SwerveControl_B.b_i];
          SwerveControl_DW.drive[SwerveControl_B.b_i] = std::fmin(std::fmax
            (SwerveControl_B.error - SwerveControl_B.vx, -SwerveControl_B.speed),
            SwerveControl_B.speed) + SwerveControl_B.vx;
          SwerveControl_B.speed =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i]
            - SwerveControl_DW.target[SwerveControl_B.b_i];
          SwerveControl_B.error = SwerveControl_P.u_Swerve_Kinematics_SteerRate *
            0.001F;
          rtb_Diff_idx_1 = SwerveControl_DW.position[SwerveControl_B.b_i];
          SwerveControl_B.vx = SwerveControl_B.speed - rtb_Diff_idx_1;
          if (std::abs(SwerveControl_B.vx) <= SwerveControl_B.error) {
            SwerveControl_DW.position[SwerveControl_B.b_i] =
              SwerveControl_B.speed;
          } else {
            if (std::isnan(SwerveControl_B.vx)) {
              SwerveControl_B.vy = (rtNaNF);
            } else if (SwerveControl_B.vx < 0.0F) {
              SwerveControl_B.vy = -1.0F;
            } else {
              SwerveControl_B.vy = (SwerveControl_B.vx > 0.0F);
            }

            SwerveControl_DW.position[SwerveControl_B.b_i] = SwerveControl_B.vy *
              SwerveControl_B.error + rtb_Diff_idx_1;
          }
        }
      }

      SwerveControl_B.raw_command[0] = SwerveControl_DW.position[0];
      SwerveControl_B.steer_ff[0] = (SwerveControl_DW.position[0] -
        SwerveControl_B.steer_ff[0]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.theta_actual[0] = SwerveControl_DW.drive[0];
      SwerveControl_B.raw_command[1] = SwerveControl_DW.position[1];
      SwerveControl_B.steer_ff[1] = (SwerveControl_DW.position[1] -
        SwerveControl_B.steer_ff[1]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.theta_actual[1] = SwerveControl_DW.drive[1];
      SwerveControl_B.raw_command[2] = SwerveControl_DW.position[2];
      SwerveControl_B.steer_ff[2] = (SwerveControl_DW.position[2] -
        SwerveControl_B.steer_ff[2]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.theta_actual[2] = SwerveControl_DW.drive[2];
      SwerveControl_B.raw_command[3] = SwerveControl_DW.position[3];
      SwerveControl_B.steer_ff[3] = (SwerveControl_DW.position[3] -
        SwerveControl_B.steer_ff[3]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.theta_actual[3] = SwerveControl_DW.drive[3];
      SwerveControl_B.ready = SwerveControl_DW.homed;
    }

    // End of MATLAB Function: '<S3>/Swerve Control'

    // MATLAB Function: '<S65>/Sync_Current_Calc' incorporates:
    //   Constant: '<S65>/Constant1'
    //   Constant: '<S65>/Constant2'
    //   Constant: '<S65>/Constant3'
    //   SignalConversion generated from: '<S111>/ SFunction '

    SwerveControl_B.x[0] = SwerveControl_B.xhat[0] -
      SwerveControl_B.theta_actual[0];
    SwerveControl_B.x[1] = SwerveControl_B.xhat_h[0] -
      SwerveControl_B.theta_actual[1];
    SwerveControl_B.x[2] = SwerveControl_B.xhat_b[0] -
      SwerveControl_B.theta_actual[2];
    SwerveControl_B.x[3] = SwerveControl_B.xhat_l[0] -
      SwerveControl_B.theta_actual[3];
    mode = (((SwerveControl_B.x[0] + SwerveControl_B.x[1]) + SwerveControl_B.x[2])
            + SwerveControl_B.x[3]) / 4.0F;
    SwerveControl_B.x[0] = std::fmin(std::fmax((SwerveControl_B.x[0] - mode) *
      static_cast<float>(-SwerveControl_P.Constant2_Value) / static_cast<float>
      (SwerveControl_P.Constant1_Value[0]), static_cast<float>
      (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_B.theta_actual[0] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.y[0] = SwerveControl_B.speed;

    // Sum: '<S66>/Diff' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //   UnitDelay: '<S66>/UD'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.error = SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[0];

    // MATLAB Function: '<S65>/Sync_Current_Calc' incorporates:
    //   Constant: '<S65>/Constant1'
    //   Constant: '<S65>/Constant2'
    //   Constant: '<S65>/Constant3'

    SwerveControl_B.x[1] = std::fmin(std::fmax((SwerveControl_B.x[1] - mode) *
      static_cast<float>(-SwerveControl_P.Constant2_Value) / static_cast<float>
      (SwerveControl_P.Constant1_Value[1]), static_cast<float>
      (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_B.theta_actual[1] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.y[1] = SwerveControl_B.speed;

    // Sum: '<S66>/Diff' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //   UnitDelay: '<S66>/UD'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    rtb_Diff_idx_1 = SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[1];

    // SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_B.theta_actual[2] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.y[2] = SwerveControl_B.speed;

    // Sum: '<S66>/Diff' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //   UnitDelay: '<S66>/UD'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.vy = SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[2];

    // SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_B.theta_actual[3] *
      SwerveControl_P.TSamp_WtEt;

    // DiscreteFilter: '<S60>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //   Sum: '<S66>/Diff'
    //   UnitDelay: '<S66>/UD'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.error = (SwerveControl_B.error -
      SwerveControl_DW.DiscreteFilter_states[0] *
      SwerveControl_P.DiscreteFilter_DenCoef[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.vx = SwerveControl_B.error;
    SwerveControl_B.DiscreteFilter[0] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.error;
    SwerveControl_B.error = (rtb_Diff_idx_1 -
      SwerveControl_P.DiscreteFilter_DenCoef[1] *
      SwerveControl_DW.DiscreteFilter_states[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    rtb_Diff_idx_1 = SwerveControl_B.error;
    SwerveControl_B.DiscreteFilter[1] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.error;
    SwerveControl_B.error = (SwerveControl_B.vy -
      SwerveControl_P.DiscreteFilter_DenCoef[1] *
      SwerveControl_DW.DiscreteFilter_states[2]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.continuity_cost = SwerveControl_B.error;
    SwerveControl_B.DiscreteFilter[2] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.error;
    SwerveControl_B.error = ((SwerveControl_B.speed -
      SwerveControl_DW.UD_DSTATE[3]) - SwerveControl_P.DiscreteFilter_DenCoef[1]
      * SwerveControl_DW.DiscreteFilter_states[3]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.DiscreteFilter[3] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.error;

    // Sum: '<S67>/Sum' incorporates:
    //   DiscreteFilter: '<S60>/Discrete Filter'
    //   Gain: '<S60>/Gain'
    //   Gain: '<S73>/Gain'
    //   Gain: '<S73>/Gain1'
    //   Sum: '<S73>/Sum'
    //   Sum: '<S73>/Sum1'

    SwerveControl_B.vy = (((SwerveControl_B.theta_actual[0] -
      SwerveControl_B.xhat[0]) * SwerveControl_P.Gain_Gain_h -
      SwerveControl_B.xhat[1]) * SwerveControl_P.Gain1_Gain_b +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[0]) +
      SwerveControl_B.x[0];

    // Saturate: '<S75>/Saturation'
    if (SwerveControl_B.vy > SwerveControl_P.Saturation_UpperSat) {
      // Saturate: '<S75>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_UpperSat;
    } else if (SwerveControl_B.vy < SwerveControl_P.Saturation_LowerSat) {
      // Saturate: '<S75>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_LowerSat;
    } else {
      // Saturate: '<S75>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_B.vy;
    }

    // End of Saturate: '<S75>/Saturation'

    // Sum: '<S78>/Sum' incorporates:
    //   DiscreteFilter: '<S60>/Discrete Filter'
    //   Gain: '<S60>/Gain'
    //   Gain: '<S84>/Gain'
    //   Gain: '<S84>/Gain1'
    //   Sum: '<S84>/Sum'
    //   Sum: '<S84>/Sum1'

    SwerveControl_B.vy = (((SwerveControl_B.theta_actual[1] -
      SwerveControl_B.xhat_h[0]) * SwerveControl_P.Gain_Gain_e0 -
      SwerveControl_B.xhat_h[1]) * SwerveControl_P.Gain1_Gain_kq +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[1]) +
      SwerveControl_B.x[1];

    // Saturate: '<S86>/Saturation'
    if (SwerveControl_B.vy > SwerveControl_P.Saturation_UpperSat_h) {
      // Saturate: '<S86>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_UpperSat_h;
    } else if (SwerveControl_B.vy < SwerveControl_P.Saturation_LowerSat_n) {
      // Saturate: '<S86>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_LowerSat_n;
    } else {
      // Saturate: '<S86>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_B.vy;
    }

    // End of Saturate: '<S86>/Saturation'

    // Sum: '<S89>/Sum' incorporates:
    //   Constant: '<S65>/Constant1'
    //   Constant: '<S65>/Constant2'
    //   Constant: '<S65>/Constant3'
    //   DiscreteFilter: '<S60>/Discrete Filter'
    //   Gain: '<S60>/Gain'
    //   Gain: '<S95>/Gain'
    //   Gain: '<S95>/Gain1'
    //   MATLAB Function: '<S65>/Sync_Current_Calc'
    //   Sum: '<S95>/Sum'
    //   Sum: '<S95>/Sum1'

    SwerveControl_B.vy = (((SwerveControl_B.theta_actual[2] -
      SwerveControl_B.xhat_b[0]) * SwerveControl_P.Gain_Gain_i -
      SwerveControl_B.xhat_b[1]) * SwerveControl_P.Gain1_Gain_g +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[2]) + std::fmin(std::
      fmax((SwerveControl_B.x[2] - mode) * static_cast<float>
           (-SwerveControl_P.Constant2_Value) / static_cast<float>
           (SwerveControl_P.Constant1_Value[2]), static_cast<float>
           (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S97>/Saturation'
    if (SwerveControl_B.vy > SwerveControl_P.Saturation_UpperSat_n) {
      // Saturate: '<S97>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_UpperSat_n;
    } else if (SwerveControl_B.vy < SwerveControl_P.Saturation_LowerSat_m) {
      // Saturate: '<S97>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_LowerSat_m;
    } else {
      // Saturate: '<S97>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_B.vy;
    }

    // End of Saturate: '<S97>/Saturation'

    // Sum: '<S100>/Sum' incorporates:
    //   Constant: '<S65>/Constant1'
    //   Constant: '<S65>/Constant2'
    //   Constant: '<S65>/Constant3'
    //   DiscreteFilter: '<S60>/Discrete Filter'
    //   Gain: '<S106>/Gain'
    //   Gain: '<S106>/Gain1'
    //   Gain: '<S60>/Gain'
    //   MATLAB Function: '<S65>/Sync_Current_Calc'
    //   Sum: '<S106>/Sum'
    //   Sum: '<S106>/Sum1'

    SwerveControl_B.vy = (((SwerveControl_B.theta_actual[3] -
      SwerveControl_B.xhat_l[0]) * SwerveControl_P.Gain_Gain_n -
      SwerveControl_B.xhat_l[1]) * SwerveControl_P.Gain1_Gain_e +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[3]) + std::fmin(std::
      fmax((SwerveControl_B.x[3] - mode) * static_cast<float>
           (-SwerveControl_P.Constant2_Value) / static_cast<float>
           (SwerveControl_P.Constant1_Value[3]), static_cast<float>
           (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S108>/Saturation'
    if (SwerveControl_B.vy > SwerveControl_P.Saturation_UpperSat_o) {
      // Saturate: '<S108>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_UpperSat_o;
    } else if (SwerveControl_B.vy < SwerveControl_P.Saturation_LowerSat_ny) {
      // Saturate: '<S108>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_LowerSat_ny;
    } else {
      // Saturate: '<S108>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_B.vy;
    }

    // End of Saturate: '<S108>/Saturation'
    // Sum: '<S74>/Add1' incorporates:
    //   Gain: '<S74>/Gain2'
    //   UnitDelay: '<S74>/Unit Delay'

    SwerveControl_B.vy = SwerveControl_P.Gain2_Gain_h[0] *
      SwerveControl_DW.UnitDelay_DSTATE[0] + SwerveControl_DW.UnitDelay_DSTATE[1]
      * SwerveControl_P.Gain2_Gain_h[2];
    mode = SwerveControl_DW.UnitDelay_DSTATE[0] * SwerveControl_P.Gain2_Gain_h[1]
      + SwerveControl_DW.UnitDelay_DSTATE[1] * SwerveControl_P.Gain2_Gain_h[3];

    // Update for UnitDelay: '<S74>/Unit Delay' incorporates:
    //   Delay: '<S67>/Delay'
    //   Gain: '<S74>/Gain2'
    //   Gain: '<S74>/Gain3'
    //   Gain: '<S74>/Gain4'
    //   Sum: '<S74>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[0] = (SwerveControl_P.Gain3_Gain_i[0] *
      SwerveControl_DW.Delay_DSTATE_b[0U] + SwerveControl_P.Gain4_Gain_d[0] *
      rtb_Subtract) + SwerveControl_B.vy;

    // Sum: '<S85>/Add1' incorporates:
    //   Gain: '<S85>/Gain2'
    //   UnitDelay: '<S85>/Unit Delay'

    SwerveControl_B.vy = SwerveControl_P.Gain2_Gain_g[0] *
      SwerveControl_DW.UnitDelay_DSTATE_p[0] +
      SwerveControl_DW.UnitDelay_DSTATE_p[1] * SwerveControl_P.Gain2_Gain_g[2];

    // Update for UnitDelay: '<S74>/Unit Delay' incorporates:
    //   Delay: '<S67>/Delay'
    //   Gain: '<S74>/Gain2'
    //   Gain: '<S74>/Gain3'
    //   Gain: '<S74>/Gain4'
    //   Sum: '<S74>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[1] = (SwerveControl_DW.Delay_DSTATE_b[0U] *
      SwerveControl_P.Gain3_Gain_i[1] + SwerveControl_P.Gain4_Gain_d[1] *
      rtb_Subtract) + mode;

    // Sum: '<S85>/Add1' incorporates:
    //   Gain: '<S85>/Gain2'
    //   UnitDelay: '<S85>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_p[0] *
      SwerveControl_P.Gain2_Gain_g[1] + SwerveControl_DW.UnitDelay_DSTATE_p[1] *
      SwerveControl_P.Gain2_Gain_g[3];

    // Update for UnitDelay: '<S85>/Unit Delay' incorporates:
    //   Delay: '<S78>/Delay'
    //   Gain: '<S85>/Gain2'
    //   Gain: '<S85>/Gain3'
    //   Gain: '<S85>/Gain4'
    //   Sum: '<S85>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[0] = (SwerveControl_P.Gain3_Gain_p[0] *
      SwerveControl_DW.Delay_DSTATE_g[0U] + SwerveControl_P.Gain4_Gain_c[0] *
      rtb_Subtract_jp) + SwerveControl_B.vy;

    // Sum: '<S96>/Add1' incorporates:
    //   Gain: '<S96>/Gain2'
    //   UnitDelay: '<S96>/Unit Delay'

    SwerveControl_B.vy = SwerveControl_P.Gain2_Gain_b[0] *
      SwerveControl_DW.UnitDelay_DSTATE_m[0] +
      SwerveControl_DW.UnitDelay_DSTATE_m[1] * SwerveControl_P.Gain2_Gain_b[2];

    // Update for UnitDelay: '<S85>/Unit Delay' incorporates:
    //   Delay: '<S78>/Delay'
    //   Gain: '<S85>/Gain2'
    //   Gain: '<S85>/Gain3'
    //   Gain: '<S85>/Gain4'
    //   Sum: '<S85>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[1] = (SwerveControl_DW.Delay_DSTATE_g[0U]
      * SwerveControl_P.Gain3_Gain_p[1] + SwerveControl_P.Gain4_Gain_c[1] *
      rtb_Subtract_jp) + mode;

    // Sum: '<S96>/Add1' incorporates:
    //   Gain: '<S96>/Gain2'
    //   UnitDelay: '<S96>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_m[0] *
      SwerveControl_P.Gain2_Gain_b[1] + SwerveControl_DW.UnitDelay_DSTATE_m[1] *
      SwerveControl_P.Gain2_Gain_b[3];

    // Update for UnitDelay: '<S96>/Unit Delay' incorporates:
    //   Delay: '<S89>/Delay'
    //   Gain: '<S96>/Gain2'
    //   Gain: '<S96>/Gain3'
    //   Gain: '<S96>/Gain4'
    //   Sum: '<S96>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[0] = (SwerveControl_P.Gain3_Gain_o[0] *
      SwerveControl_DW.Delay_DSTATE_l[0U] + SwerveControl_P.Gain4_Gain_g[0] *
      rtb_Subtract_g) + SwerveControl_B.vy;

    // Sum: '<S107>/Add1' incorporates:
    //   Gain: '<S107>/Gain2'
    //   UnitDelay: '<S107>/Unit Delay'

    SwerveControl_B.vy = SwerveControl_P.Gain2_Gain[0] *
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] * SwerveControl_P.Gain2_Gain[2];

    // Update for UnitDelay: '<S96>/Unit Delay' incorporates:
    //   Delay: '<S89>/Delay'
    //   Gain: '<S96>/Gain2'
    //   Gain: '<S96>/Gain3'
    //   Gain: '<S96>/Gain4'
    //   Sum: '<S96>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[1] = (SwerveControl_DW.Delay_DSTATE_l[0U]
      * SwerveControl_P.Gain3_Gain_o[1] + SwerveControl_P.Gain4_Gain_g[1] *
      rtb_Subtract_g) + mode;

    // Sum: '<S107>/Add1' incorporates:
    //   Gain: '<S107>/Gain2'
    //   UnitDelay: '<S107>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_mk[0] * SwerveControl_P.Gain2_Gain
      [1] + SwerveControl_DW.UnitDelay_DSTATE_mk[1] *
      SwerveControl_P.Gain2_Gain[3];

    // Update for UnitDelay: '<S107>/Unit Delay' incorporates:
    //   Delay: '<S100>/Delay'
    //   Gain: '<S107>/Gain2'
    //   Gain: '<S107>/Gain3'
    //   Gain: '<S107>/Gain4'
    //   Sum: '<S107>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_mk[0] = (SwerveControl_P.Gain3_Gain[0] *
      SwerveControl_DW.Delay_DSTATE[0U] + SwerveControl_P.Gain4_Gain[0] *
      rtb_Subtract_a) + SwerveControl_B.vy;
    SwerveControl_DW.UnitDelay_DSTATE_mk[1] = (SwerveControl_DW.Delay_DSTATE[0U]
      * SwerveControl_P.Gain3_Gain[1] + SwerveControl_P.Gain4_Gain[1] *
      rtb_Subtract_a) + mode;

    // Update for UnitDelay: '<S66>/UD' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[0] = SwerveControl_B.y[0];

    // Update for DiscreteFilter: '<S60>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[0] = SwerveControl_B.vx;

    // Update for UnitDelay: '<S66>/UD' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[1] = SwerveControl_B.y[1];

    // Update for DiscreteFilter: '<S60>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[1] = rtb_Diff_idx_1;

    // Update for UnitDelay: '<S66>/UD' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[2] = SwerveControl_B.y[2];

    // Update for DiscreteFilter: '<S60>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[2] = SwerveControl_B.continuity_cost;

    // Update for UnitDelay: '<S66>/UD' incorporates:
    //   SampleTimeMath: '<S66>/TSamp'
    //
    //  About '<S66>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S66>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[3] = SwerveControl_B.speed;

    // Update for DiscreteFilter: '<S60>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[3] = SwerveControl_B.error;

    // Update for Delay: '<S100>/Delay'
    SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_DW.Delay_DSTATE[1];
    SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_B.Saturation_f;

    // Update for Delay: '<S89>/Delay'
    SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_DW.Delay_DSTATE_l[1];
    SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_B.Saturation_e;

    // Update for Delay: '<S78>/Delay'
    SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_DW.Delay_DSTATE_g[1];
    SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_B.Saturation_p;

    // Update for Delay: '<S67>/Delay'
    SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_DW.Delay_DSTATE_b[1];
    SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_B.Saturation;
    srUpdateBC(SwerveControl_DW.Chassis_Control_Enabled_SubsysR);
  } else if (SwerveControl_DW.Chassis_Control_Enabled_MODE) {
    // Disable for Saturate: '<S75>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S86>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S97>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S108>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_f = SwerveControl_P.DJI_Current_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[0] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[0] = SwerveControl_P.steer_ff_Y0;

    // Disable for Outport: '<S1>/dm_kp'
    SwerveControl_B.dm_kp[0] = SwerveControl_P.dm_kp_Y0;

    // Disable for Outport: '<S1>/dm_kd'
    SwerveControl_B.dm_kd[0] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[1] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[1] = SwerveControl_P.steer_ff_Y0;

    // Disable for Outport: '<S1>/dm_kp'
    SwerveControl_B.dm_kp[1] = SwerveControl_P.dm_kp_Y0;

    // Disable for Outport: '<S1>/dm_kd'
    SwerveControl_B.dm_kd[1] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[2] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[2] = SwerveControl_P.steer_ff_Y0;

    // Disable for Outport: '<S1>/dm_kp'
    SwerveControl_B.dm_kp[2] = SwerveControl_P.dm_kp_Y0;

    // Disable for Outport: '<S1>/dm_kd'
    SwerveControl_B.dm_kd[2] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[3] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[3] = SwerveControl_P.steer_ff_Y0;

    // Disable for Outport: '<S1>/dm_kp'
    SwerveControl_B.dm_kp[3] = SwerveControl_P.dm_kp_Y0;

    // Disable for Outport: '<S1>/dm_kd'
    SwerveControl_B.dm_kd[3] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/ready'
    SwerveControl_B.ready = SwerveControl_P.ready_Y0;
    SwerveControl_DW.Chassis_Control_Enabled_MODE = false;
  }

  // End of Inport generated from: '<Root>/In Bus Element3'
  // End of Outputs for SubSystem: '<Root>/Chassis_Control_Enabled'

  // SignalConversion generated from: '<Root>/Chassis_Output_Bus_Outport_1'
  SwerveControl_B.dji_current[0] = SwerveControl_B.Saturation;
  SwerveControl_B.dji_current[1] = SwerveControl_B.Saturation_p;
  SwerveControl_B.dji_current[2] = SwerveControl_B.Saturation_e;
  SwerveControl_B.dji_current[3] = SwerveControl_B.Saturation_f;

  // Gain: '<Root>/Gain' incorporates:
  //   Inport generated from: '<Root>/In Bus Element4'

  SwerveControl_B.Gain = SwerveControl_P.Gain_Gain_eq *
    SwerveControl_U.Chassis_Input_Bus_yaw;

  // Gain: '<Root>/Gain1' incorporates:
  //   Inport generated from: '<Root>/In Bus Element5'

  SwerveControl_B.Gain1 = SwerveControl_P.Gain1_Gain_h *
    SwerveControl_U.Chassis_Input_Bus_gyro_z;

  // Outport generated from: '<Root>/Out Bus Element6'
  SwerveControl_Y.Chassis_Output_Bus_ready = SwerveControl_B.ready;

  // Outport generated from: '<Root>/Out Bus Element1'
  SwerveControl_Y.Chassis_Output_Bus_dji_current[0] = SwerveControl_B.Saturation;
  SwerveControl_Y.Chassis_Output_Bus_dji_current[1] =
    SwerveControl_B.Saturation_p;
  SwerveControl_Y.Chassis_Output_Bus_dji_current[2] =
    SwerveControl_B.Saturation_e;
  SwerveControl_Y.Chassis_Output_Bus_dji_current[3] =
    SwerveControl_B.Saturation_f;

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[0] = SwerveControl_B.raw_command[0];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[0] = SwerveControl_B.steer_ff[0];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[0] = SwerveControl_B.dm_kp[0];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[0] = SwerveControl_B.dm_kd[0];

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[1] = SwerveControl_B.raw_command[1];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[1] = SwerveControl_B.steer_ff[1];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[1] = SwerveControl_B.dm_kp[1];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[1] = SwerveControl_B.dm_kd[1];

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[2] = SwerveControl_B.raw_command[2];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[2] = SwerveControl_B.steer_ff[2];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[2] = SwerveControl_B.dm_kp[2];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[2] = SwerveControl_B.dm_kd[2];

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[3] = SwerveControl_B.raw_command[3];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[3] = SwerveControl_B.steer_ff[3];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[3] = SwerveControl_B.dm_kp[3];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[3] = SwerveControl_B.dm_kd[3];

  // Update absolute time for base rate
  // The "clockTick0" counts the number of times the code of this task has
  //  been executed. The absolute time is the multiplication of "clockTick0"
  //  and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
  //  overflow during the application lifespan selected.

  (&SwerveControl_M)->Timing.taskTime0 =
    ((double)(++(&SwerveControl_M)->Timing.clockTick0)) * (&SwerveControl_M)
    ->Timing.stepSize0;
}

// Model initialize function
void SwerveController::initialize()
{
  // Registration code
  rtmSetTFinal((&SwerveControl_M), 120.0);
  (&SwerveControl_M)->Timing.stepSize0 = 0.001;

  // External mode info
  (&SwerveControl_M)->Sizes.checksums[0] = (1684240881U);
  (&SwerveControl_M)->Sizes.checksums[1] = (1119534763U);
  (&SwerveControl_M)->Sizes.checksums[2] = (876819260U);
  (&SwerveControl_M)->Sizes.checksums[3] = (2115482427U);

  {
    static const sysRanDType rtAlwaysEnabled{ SUBSYS_RAN_BC_ENABLE };

    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[7];
    (&SwerveControl_M)->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysR;
    systemRan[2] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysR;
    systemRan[3] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysR;
    systemRan[4] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysR;
    systemRan[5] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysR;
    systemRan[6] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr((&SwerveControl_M)->extModeInfo,
      &(&SwerveControl_M)->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr((&SwerveControl_M)->extModeInfo, (&SwerveControl_M)
                        ->Sizes.checksums);
    rteiSetTPtr((&SwerveControl_M)->extModeInfo, rtmGetTPtr((&SwerveControl_M)));
  }

  // InitializeConditions for UnitDelay: '<S74>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[0] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S85>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[0] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S96>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[0] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S107>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S74>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[1] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S85>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[1] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S96>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[1] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S107>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S66>/UD'
  //
  //  Block description for '<S66>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[0] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[0] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S66>/UD'
  //
  //  Block description for '<S66>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[1] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[1] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S66>/UD'
  //
  //  Block description for '<S66>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[2] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[2] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S66>/UD'
  //
  //  Block description for '<S66>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[3] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S60>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[3] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for Delay: '<S100>/Delay'
  SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S89>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S78>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S67>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_P.Delay_InitialCondition_d;

  // InitializeConditions for Delay: '<S100>/Delay'
  SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S89>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S78>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S67>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_P.Delay_InitialCondition_d;

  // SystemInitialize for Saturate: '<S75>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S86>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S97>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S108>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_f = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[0] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[0] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kp'
  SwerveControl_B.dm_kp[0] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kd'
  SwerveControl_B.dm_kd[0] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[1] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[1] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kp'
  SwerveControl_B.dm_kp[1] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kd'
  SwerveControl_B.dm_kd[1] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[2] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[2] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kp'
  SwerveControl_B.dm_kp[2] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kd'
  SwerveControl_B.dm_kd[2] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[3] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[3] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kp'
  SwerveControl_B.dm_kp[3] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for Outport: '<S1>/dm_kd'
  SwerveControl_B.dm_kd[3] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/ready'
  SwerveControl_B.ready = SwerveControl_P.ready_Y0;

  // End of SystemInitialize for SubSystem: '<Root>/Chassis_Control_Enabled'
}

// Model terminate function
void SwerveController::terminate()
{
  // (no terminate code required)
}

// Constructor
SwerveController::SwerveController() :
  SwerveControl_U(),
  SwerveControl_Y(),
  SwerveControl_B(),
  SwerveControl_DW(),
  SwerveControl_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
SwerveController::~SwerveController() = default;

// Real-Time Model get method
SwerveController::RT_MODEL_SwerveControl_T * SwerveController::getRTM()
{
  return (&SwerveControl_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
