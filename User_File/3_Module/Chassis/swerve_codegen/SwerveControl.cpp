//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.cpp
//
// Code generated for Simulink model 'SwerveControl'.
//
// Model version                  : 1.33
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Wed Dec 16 21:22:05 2026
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
  float mode;
  float rtb_Assignment_idx_0;
  float rtb_Assignment_idx_1;
  float rtb_Assignment_idx_2;
  float rtb_Subtract_a;
  float rtb_Subtract_g;
  float rtb_Subtract_jp;
  float rtb_Sum;
  float twist_planned_idx_0;
  float twist_planned_idx_1;
  float twist_planned_idx_2;
  int32_t qY;
  uint32_t qY_0;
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
      // InitializeConditions for UnitDelay: '<S75>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[0] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S86>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[0] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S97>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[0] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S108>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S75>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[1] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S86>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[1] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S97>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[1] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S108>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S1>/Ready_z1'
      SwerveControl_DW.Ready_z1_DSTATE =
        SwerveControl_P.Ready_z1_InitialCondition;

      // InitializeConditions for UnitDelay: '<S1>/PlannedTwist_z1'
      SwerveControl_DW.PlannedTwist_z1_DSTATE[2] =
        SwerveControl_P.PlannedTwist_z1_InitialConditio;

      // InitializeConditions for UnitDelay: '<S67>/UD'
      //
      //  Block description for '<S67>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[0] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[0] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S67>/UD'
      //
      //  Block description for '<S67>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[1] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[1] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S67>/UD'
      //
      //  Block description for '<S67>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[2] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[2] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S67>/UD'
      //
      //  Block description for '<S67>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[3] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[3] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // SystemReset for MATLAB Function: '<S2>/Heading_StateMachine'
      SwerveControl_DW.yaw_latch_not_empty = false;
      SwerveControl_DW.releasing = false;
      SwerveControl_DW.stable_ticks = 0U;

      // InitializeConditions for Delay: '<S101>/Delay'
      SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S90>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[0] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S79>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[0] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S68>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[0] =
        SwerveControl_P.Delay_InitialCondition_d;

      // SystemReset for MATLAB Function: '<S5>/Plan_Twist'
      SwerveControl_DW.velocity_world[0] = 0.0F;

      // InitializeConditions for Delay: '<S101>/Delay'
      SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S90>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[1] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S79>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[1] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S68>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[1] =
        SwerveControl_P.Delay_InitialCondition_d;

      // SystemReset for MATLAB Function: '<S5>/Plan_Twist'
      SwerveControl_DW.velocity_world[1] = 0.0F;
      SwerveControl_DW.yaw_rate = 0.0F;

      // SystemReset for MATLAB Function: '<S3>/Swerve Control'
      SwerveControl_DW.position_not_empty = false;
      SwerveControl_DW.Chassis_Control_Enabled_MODE = true;
    }

    // Sum: '<S75>/Subtract' incorporates:
    //   Gain: '<S75>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S75>/Unit Delay'

    SwerveControl_B.Subtract = SwerveControl_U.Chassis_Input_Bus_dji_vel[0] -
      (SwerveControl_P.Gain_Gain[0] * SwerveControl_DW.UnitDelay_DSTATE[0] +
       SwerveControl_P.Gain_Gain[1] * SwerveControl_DW.UnitDelay_DSTATE[1]);

    // Sum: '<S75>/Add' incorporates:
    //   Gain: '<S75>/Gain1'
    //   UnitDelay: '<S75>/Unit Delay'

    SwerveControl_B.xhat[0] = SwerveControl_P.Gain1_Gain[0] *
      SwerveControl_B.Subtract + SwerveControl_DW.UnitDelay_DSTATE[0];
    SwerveControl_B.xhat[1] = SwerveControl_P.Gain1_Gain[1] *
      SwerveControl_B.Subtract + SwerveControl_DW.UnitDelay_DSTATE[1];

    // Sum: '<S86>/Subtract' incorporates:
    //   Gain: '<S86>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S86>/Unit Delay'

    rtb_Subtract_jp = SwerveControl_U.Chassis_Input_Bus_dji_vel[1] -
      (SwerveControl_P.Gain_Gain_e[0] * SwerveControl_DW.UnitDelay_DSTATE_p[0] +
       SwerveControl_P.Gain_Gain_e[1] * SwerveControl_DW.UnitDelay_DSTATE_p[1]);

    // Sum: '<S86>/Add' incorporates:
    //   Gain: '<S86>/Gain1'
    //   UnitDelay: '<S86>/Unit Delay'

    SwerveControl_B.xhat_h[0] = SwerveControl_P.Gain1_Gain_a[0] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[0];
    SwerveControl_B.xhat_h[1] = SwerveControl_P.Gain1_Gain_a[1] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[1];

    // Sum: '<S97>/Subtract' incorporates:
    //   Gain: '<S97>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S97>/Unit Delay'

    rtb_Subtract_g = SwerveControl_U.Chassis_Input_Bus_dji_vel[2] -
      (SwerveControl_P.Gain_Gain_o[0] * SwerveControl_DW.UnitDelay_DSTATE_m[0] +
       SwerveControl_P.Gain_Gain_o[1] * SwerveControl_DW.UnitDelay_DSTATE_m[1]);

    // Sum: '<S97>/Add' incorporates:
    //   Gain: '<S97>/Gain1'
    //   UnitDelay: '<S97>/Unit Delay'

    SwerveControl_B.xhat_b[0] = SwerveControl_P.Gain1_Gain_k[0] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[0];
    SwerveControl_B.xhat_b[1] = SwerveControl_P.Gain1_Gain_k[1] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[1];

    // Sum: '<S108>/Subtract' incorporates:
    //   Gain: '<S108>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S108>/Unit Delay'

    rtb_Subtract_a = SwerveControl_U.Chassis_Input_Bus_dji_vel[3] -
      (SwerveControl_P.Gain_Gain_c[0] * SwerveControl_DW.UnitDelay_DSTATE_mk[0]
       + SwerveControl_P.Gain_Gain_c[1] * SwerveControl_DW.UnitDelay_DSTATE_mk[1]);

    // Sum: '<S108>/Add' incorporates:
    //   Gain: '<S108>/Gain1'
    //   UnitDelay: '<S108>/Unit Delay'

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

    // Sum: '<S108>/Add' incorporates:
    //   Gain: '<S108>/Gain1'
    //   UnitDelay: '<S108>/Unit Delay'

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
    //   MATLAB Function: '<S5>/Plan_Twist'
    //   UnitDelay: '<S1>/PlannedTwist_z1'
    //   UnitDelay: '<S1>/Ready_z1'

    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.yaw_latch_not_empty) ^ 1)) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.yaw_latch_not_empty = true;
    }

    mode = 2.0F;
    SwerveControl_B.s = 0.0F;
    tied = static_cast<int32_t>(SwerveControl_DW.Ready_z1_DSTATE) ^ 1;
    if (tied) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.releasing = false;
      SwerveControl_DW.stable_ticks = 0U;
    } else if (std::abs(SwerveControl_U.Chassis_Input_Bus_twist[2]) > 0.001F) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.releasing = true;
      SwerveControl_DW.stable_ticks = 0U;
      mode = 1.0F;
    } else if (SwerveControl_DW.releasing) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      if (std::abs(SwerveControl_DW.PlannedTwist_z1_DSTATE[2]) <= 0.01F) {
        if (std::abs(SwerveControl_U.Chassis_Input_Bus_gyro_z) <= 0.05F) {
          qY_0 = SwerveControl_DW.stable_ticks + 1U;
          if (SwerveControl_DW.stable_ticks + 1U > 65535U) {
            qY_0 = 65535U;
          }

          if (static_cast<uint16_t>(qY_0) <= 50) {
            SwerveControl_DW.stable_ticks = static_cast<uint16_t>(qY_0);
          } else {
            SwerveControl_DW.stable_ticks = 50U;
          }
        } else {
          SwerveControl_DW.stable_ticks = 0U;
        }
      } else {
        SwerveControl_DW.stable_ticks = 0U;
      }

      SwerveControl_DW.releasing = (SwerveControl_DW.stable_ticks < 50);
    } else if (SwerveControl_U.Chassis_Input_Bus_twist[0] *
               SwerveControl_U.Chassis_Input_Bus_twist[0] +
               SwerveControl_U.Chassis_Input_Bus_twist[1] *
               SwerveControl_U.Chassis_Input_Bus_twist[1] <= 2.5E-5F) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
    } else {
      mode = 3.0F;
      SwerveControl_B.s = SwerveControl_DW.yaw_latch -
        SwerveControl_U.Chassis_Input_Bus_yaw;
      if (SwerveControl_B.s > 3.14159274F) {
        SwerveControl_B.s -= 6.28318548F;
      } else if (SwerveControl_B.s < -3.14159274F) {
        SwerveControl_B.s += 6.28318548F;
      }
    }

    SwerveControl_B.target_yaw = SwerveControl_DW.yaw_latch;

    // MultiPortSwitch: '<S2>/Mode_Wz_Switch' incorporates:
    //   Constant: '<S2>/Constant'
    //   Inport generated from: '<Root>/In Bus Element'

    switch (static_cast<int32_t>(mode)) {
     case 1:
      rtb_Sum = SwerveControl_U.Chassis_Input_Bus_twist[2];
      break;

     case 2:
      rtb_Sum = SwerveControl_P.Constant_Value;
      break;

     default:
      // DeadZone: '<S2>/Dead Zone' incorporates:
      //   MATLAB Function: '<S2>/Heading_StateMachine'

      if (SwerveControl_B.s > SwerveControl_P.DeadZone_End) {
        SwerveControl_B.fastest = SwerveControl_B.s -
          SwerveControl_P.DeadZone_End;
      } else if (SwerveControl_B.s >= SwerveControl_P.DeadZone_Start) {
        SwerveControl_B.fastest = 0.0F;
      } else {
        SwerveControl_B.fastest = SwerveControl_B.s -
          SwerveControl_P.DeadZone_Start;
      }

      // Gain: '<S47>/Proportional Gain' incorporates:
      //   DeadZone: '<S2>/Dead Zone'

      rtb_Sum = SwerveControl_P.PIDController_P * SwerveControl_B.fastest;

      // Saturate: '<S49>/Saturation'
      if (rtb_Sum > SwerveControl_P.PIDController_UpperSaturationLi) {
        rtb_Sum = SwerveControl_P.PIDController_UpperSaturationLi;
      } else if (rtb_Sum < SwerveControl_P.PIDController_LowerSaturationLi) {
        rtb_Sum = SwerveControl_P.PIDController_LowerSaturationLi;
      }

      // End of Saturate: '<S49>/Saturation'
      break;
    }

    // End of MultiPortSwitch: '<S2>/Mode_Wz_Switch'

    // Assignment: '<S2>/Assignment' incorporates:
    //   Inport generated from: '<Root>/In Bus Element'
    //   SignalConversion generated from: '<S2>/Assignment'

    rtb_Assignment_idx_0 = SwerveControl_U.Chassis_Input_Bus_twist[0];

    // MATLAB Function: '<S5>/Plan_Twist'
    twist_planned_idx_0 = 0.0F;

    // Assignment: '<S2>/Assignment' incorporates:
    //   Inport generated from: '<Root>/In Bus Element'
    //   SignalConversion generated from: '<S2>/Assignment'

    rtb_Assignment_idx_1 = SwerveControl_U.Chassis_Input_Bus_twist[1];

    // MATLAB Function: '<S5>/Plan_Twist'
    twist_planned_idx_1 = 0.0F;
    twist_planned_idx_2 = 0.0F;

    // Assignment: '<S2>/Assignment'
    rtb_Assignment_idx_2 = rtb_Sum;

    // MATLAB Function: '<S5>/Plan_Twist' incorporates:
    //   Assignment: '<S2>/Assignment'
    //   Inport generated from: '<Root>/In Bus Element'
    //   Inport generated from: '<Root>/In Bus Element4'
    //   SignalConversion generated from: '<S2>/Assignment'

    if (tied) {
      SwerveControl_DW.velocity_world[0] = 0.0F;
      SwerveControl_DW.velocity_world[1] = 0.0F;
      SwerveControl_DW.yaw_rate = 0.0F;
    } else {
      mode = std::cos(SwerveControl_U.Chassis_Input_Bus_yaw);
      SwerveControl_B.s = std::sin(SwerveControl_U.Chassis_Input_Bus_yaw);
      SwerveControl_B.speed_limit = 0.5F * SwerveControl_P.SwerveChassisLength;
      SwerveControl_B.x[0] = SwerveControl_B.speed_limit;
      SwerveControl_B.x[2] = -SwerveControl_B.speed_limit;
      SwerveControl_B.speed_limit = 0.5F * SwerveControl_P.SwerveChassisWidth;
      SwerveControl_B.y[0] = SwerveControl_B.speed_limit;
      SwerveControl_B.y[1] = -SwerveControl_B.speed_limit;
      SwerveControl_B.best_continuity = rtb_Sum * SwerveControl_B.x[0] +
        SwerveControl_U.Chassis_Input_Bus_twist[1];
      twist_planned_idx_0 = SwerveControl_U.Chassis_Input_Bus_twist[0] - rtb_Sum
        * -SwerveControl_B.speed_limit;
      twist_planned_idx_1 = SwerveControl_U.Chassis_Input_Bus_twist[0] - rtb_Sum
        * SwerveControl_B.speed_limit;
      twist_planned_idx_2 = rtb_Sum * SwerveControl_B.x[2] +
        SwerveControl_U.Chassis_Input_Bus_twist[1];
      SwerveControl_B.fastest = std::fmax(std::fmax(std::fmax(std::fmax(0.0F,
        rt_hypotf_snf(twist_planned_idx_1, SwerveControl_B.best_continuity)),
        rt_hypotf_snf(twist_planned_idx_0, SwerveControl_B.best_continuity)),
        rt_hypotf_snf(twist_planned_idx_0, twist_planned_idx_2)), rt_hypotf_snf
        (twist_planned_idx_1, twist_planned_idx_2));
      SwerveControl_B.speed_limit = std::fmax(0.0F,
        SwerveControl_P.SwerveDriveMaxSpeed - 0.01F) *
        SwerveControl_P.SwerveWheelRadius / SwerveControl_P.SwerveGearRatio;
      if (SwerveControl_B.fastest > SwerveControl_B.speed_limit) {
        rtb_Sum = SwerveControl_B.speed_limit / SwerveControl_B.fastest;
        rtb_Assignment_idx_0 = SwerveControl_U.Chassis_Input_Bus_twist[0] *
          rtb_Sum;
        rtb_Assignment_idx_1 = SwerveControl_U.Chassis_Input_Bus_twist[1] *
          rtb_Sum;
        rtb_Assignment_idx_2 *= rtb_Sum;
      }

      twist_planned_idx_0 = (mode * rtb_Assignment_idx_0 - SwerveControl_B.s *
        rtb_Assignment_idx_1) - SwerveControl_DW.velocity_world[0];
      twist_planned_idx_1 = (SwerveControl_B.s * rtb_Assignment_idx_0 + mode *
        rtb_Assignment_idx_1) - SwerveControl_DW.velocity_world[1];
      rtb_Sum = rtb_Assignment_idx_2 - SwerveControl_DW.yaw_rate;
      SwerveControl_B.fastest = mode * twist_planned_idx_0 + SwerveControl_B.s *
        twist_planned_idx_1;
      rtb_Assignment_idx_2 = -SwerveControl_B.s * twist_planned_idx_0 + mode *
        twist_planned_idx_1;
      twist_planned_idx_2 = rtb_Sum * SwerveControl_B.x[0] +
        rtb_Assignment_idx_2;
      rtb_Assignment_idx_0 = SwerveControl_B.fastest - rtb_Sum *
        SwerveControl_B.y[1];
      SwerveControl_B.fastest -= rtb_Sum * SwerveControl_B.y[0];
      rtb_Assignment_idx_2 += rtb_Sum * SwerveControl_B.x[2];
      SwerveControl_B.speed_limit = std::fmax(std::fmax(std::fmax(std::fmax(0.0F,
        rt_hypotf_snf(SwerveControl_B.fastest, twist_planned_idx_2)),
        rt_hypotf_snf(rtb_Assignment_idx_0, twist_planned_idx_2)), rt_hypotf_snf
        (rtb_Assignment_idx_0, rtb_Assignment_idx_2)), rt_hypotf_snf
        (SwerveControl_B.fastest, rtb_Assignment_idx_2));
      SwerveControl_B.fastest = std::fmax(0.0F,
        SwerveControl_P.Twist_Planner_AccelerationLimit) * 0.001F;
      rtb_Assignment_idx_2 = 1.0F;
      if (SwerveControl_B.speed_limit > SwerveControl_B.fastest) {
        rtb_Assignment_idx_2 = SwerveControl_B.fastest /
          SwerveControl_B.speed_limit;
      }

      SwerveControl_DW.velocity_world[0] += rtb_Assignment_idx_2 *
        twist_planned_idx_0;
      SwerveControl_DW.velocity_world[1] += rtb_Assignment_idx_2 *
        twist_planned_idx_1;
      SwerveControl_DW.yaw_rate += rtb_Assignment_idx_2 * rtb_Sum;
      twist_planned_idx_0 = mode * SwerveControl_DW.velocity_world[0] +
        SwerveControl_B.s * SwerveControl_DW.velocity_world[1];
      twist_planned_idx_1 = -SwerveControl_B.s *
        SwerveControl_DW.velocity_world[0] + mode *
        SwerveControl_DW.velocity_world[1];
      twist_planned_idx_2 = SwerveControl_DW.yaw_rate;
    }

    // MATLAB Function: '<S3>/Swerve Control' incorporates:
    //   Inport generated from: '<Root>/In Bus Element1'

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
      SwerveControl_B.x[0] = 0.0F;
      SwerveControl_DW.position[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos[1];
      SwerveControl_DW.target[1] = 0.0F;
      SwerveControl_DW.holding[1] = true;
      SwerveControl_DW.drive[1] = 0.0F;
      SwerveControl_B.raw_command[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [1];
      SwerveControl_B.steer_ff[1] = 0.0F;
      SwerveControl_B.x[1] = 0.0F;
      SwerveControl_DW.position[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos[2];
      SwerveControl_DW.target[2] = 0.0F;
      SwerveControl_DW.holding[2] = true;
      SwerveControl_DW.drive[2] = 0.0F;
      SwerveControl_B.raw_command[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [2];
      SwerveControl_B.steer_ff[2] = 0.0F;
      SwerveControl_B.x[2] = 0.0F;
      SwerveControl_DW.position[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos[3];
      SwerveControl_DW.target[3] = 0.0F;
      SwerveControl_DW.holding[3] = true;
      SwerveControl_DW.drive[3] = 0.0F;
      SwerveControl_B.raw_command[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [3];
      SwerveControl_B.steer_ff[3] = 0.0F;
      SwerveControl_B.x[3] = 0.0F;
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
        SwerveControl_B.best_continuity =
          SwerveControl_P.u_Swerve_Kinematics_HomeRate * 0.001F;
        mode = SwerveControl_P.u_Swerve_Kinematics_SteeringOff[0] -
          SwerveControl_DW.position[0];
        if (std::abs(mode) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[0] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[0];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (mode > 0.0F);
          }

          SwerveControl_DW.position[0] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        mode = SwerveControl_P.u_Swerve_Kinematics_SteeringOff[1] -
          SwerveControl_DW.position[1];
        if (std::abs(mode) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[1] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[1];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (mode > 0.0F);
          }

          SwerveControl_DW.position[1] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        mode = SwerveControl_P.u_Swerve_Kinematics_SteeringOff[2] -
          SwerveControl_DW.position[2];
        if (std::abs(mode) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[2] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[2];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (mode > 0.0F);
          }

          SwerveControl_DW.position[2] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        mode = SwerveControl_P.u_Swerve_Kinematics_SteeringOff[3] -
          SwerveControl_DW.position[3];
        if (std::abs(mode) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[3] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[3];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (mode > 0.0F);
          }

          SwerveControl_DW.position[3] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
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
            qY_0 = SwerveControl_DW.dwell + /*MW:OvSatOk*/ 1U;
            if (SwerveControl_DW.dwell + 1U < SwerveControl_DW.dwell) {
              qY_0 = UINT32_MAX;
            }

            SwerveControl_DW.dwell = qY_0;
          } else {
            SwerveControl_DW.dwell = 0U;
          }
        } else {
          SwerveControl_DW.dwell = 0U;
        }

        SwerveControl_B.fastest = std::fmax(1.0F, std::ceil
          (SwerveControl_P.u_Swerve_Kinematics_HomeDwellTi / 0.001F));
        if (SwerveControl_B.fastest < 4.2949673E+9F) {
          qY_0 = static_cast<uint32_t>(SwerveControl_B.fastest);
        } else {
          qY_0 = UINT32_MAX;
        }

        SwerveControl_DW.homed = (SwerveControl_DW.dwell >= qY_0);
        SwerveControl_DW.drive[0] = 0.0F;
        SwerveControl_DW.drive[1] = 0.0F;
        SwerveControl_DW.drive[2] = 0.0F;
        SwerveControl_DW.drive[3] = 0.0F;
      } else {
        SwerveControl_B.x[0] = SwerveControl_P.SwerveChassisLength / 2.0F;
        SwerveControl_B.x[1] = SwerveControl_P.SwerveChassisLength / 2.0F;
        mode = -SwerveControl_P.SwerveChassisLength / 2.0F;
        SwerveControl_B.x[2] = mode;
        SwerveControl_B.x[3] = mode;
        SwerveControl_B.y[0] = SwerveControl_P.SwerveChassisWidth / 2.0F;
        mode = -SwerveControl_P.SwerveChassisWidth / 2.0F;
        SwerveControl_B.y[1] = mode;
        SwerveControl_B.y[2] = mode;
        SwerveControl_B.y[3] = SwerveControl_P.SwerveChassisWidth / 2.0F;
        for (SwerveControl_B.b_i = 0; SwerveControl_B.b_i < 4;
             SwerveControl_B.b_i++) {
          rtb_Sum = twist_planned_idx_0 - twist_planned_idx_2 *
            SwerveControl_B.y[SwerveControl_B.b_i];
          SwerveControl_B.speed_limit = twist_planned_idx_2 *
            SwerveControl_B.x[SwerveControl_B.b_i] + twist_planned_idx_1;
          mode = rt_hypotf_snf(rtb_Sum, SwerveControl_B.speed_limit);
          if (mode <= 0.01F) {
            SwerveControl_DW.holding[SwerveControl_B.b_i] = true;
          } else if (mode >= 0.02F) {
            SwerveControl_DW.holding[SwerveControl_B.b_i] = false;
          }

          SwerveControl_B.s = 0.0F;
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.holding[SwerveControl_B.b_i]) ^
                                1)) {
            SwerveControl_B.s = rt_atan2f_snf(SwerveControl_B.speed_limit,
              rtb_Sum);
            SwerveControl_B.fastest =
              SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i];
            rtb_Sum = SwerveControl_B.fastest -
              SwerveControl_DW.position[SwerveControl_B.b_i];
            rtb_Assignment_idx_0 = SwerveControl_DW.target[SwerveControl_B.b_i];
            SwerveControl_B.fastest = std::round((SwerveControl_B.fastest -
              SwerveControl_B.s) / 3.14159274F);
            if (SwerveControl_B.fastest < 2.14748365E+9F) {
              if (SwerveControl_B.fastest >= -2.14748365E+9F) {
                SwerveControl_B.k = static_cast<int32_t>(SwerveControl_B.fastest);
              } else {
                SwerveControl_B.k = INT32_MIN;
              }
            } else {
              SwerveControl_B.k = INT32_MAX;
            }

            SwerveControl_B.fastest = 0.0F;
            SwerveControl_B.continuing_k = 0;
            rtb_Assignment_idx_1 = (rtInfF);
            for (SwerveControl_B.b_step = 0; SwerveControl_B.b_step < 11;
                 SwerveControl_B.b_step++) {
              if (static_cast<bool>((SwerveControl_B.b_step - 5 < INT32_MIN -
                                     SwerveControl_B.k) & (SwerveControl_B.k < 0)))
              {
                qY = INT32_MIN;
              } else if (static_cast<bool>((SwerveControl_B.b_step - 5 >
                           INT32_MAX - SwerveControl_B.k) & (SwerveControl_B.k >
                0))) {
                qY = INT32_MAX;
              } else {
                qY = (SwerveControl_B.b_step + SwerveControl_B.k) - 5;
              }

              rtb_Assignment_idx_2 = static_cast<float>(qY) * 3.14159274F +
                SwerveControl_B.s;
              SwerveControl_B.speed_limit = std::abs(rtb_Assignment_idx_2 -
                rtb_Assignment_idx_0);
              if ((SwerveControl_B.speed_limit < rtb_Assignment_idx_1 - 1.0E-6F)
                  || ((std::abs(SwerveControl_B.speed_limit -
                                rtb_Assignment_idx_1) <= 1.0E-6F) && (std::abs
                    (rtb_Assignment_idx_2) < std::abs(SwerveControl_B.fastest))))
              {
                SwerveControl_B.fastest = rtb_Assignment_idx_2;
                SwerveControl_B.continuing_k = qY;
                rtb_Assignment_idx_1 = SwerveControl_B.speed_limit;
              }
            }

            rtb_Assignment_idx_1 = 0.0F;
            SwerveControl_B.b_step = 0;
            SwerveControl_B.speed_limit = (rtInfF);
            SwerveControl_B.best_continuity = (rtInfF);
            for (SwerveControl_B.c_step = 0; SwerveControl_B.c_step < 11;
                 SwerveControl_B.c_step++) {
              if (static_cast<bool>((SwerveControl_B.c_step - 5 < INT32_MIN -
                                     SwerveControl_B.k) & (SwerveControl_B.k < 0)))
              {
                qY = INT32_MIN;
              } else if (static_cast<bool>((SwerveControl_B.c_step - 5 >
                           INT32_MAX - SwerveControl_B.k) & (SwerveControl_B.k >
                0))) {
                qY = INT32_MAX;
              } else {
                qY = (SwerveControl_B.c_step + SwerveControl_B.k) - 5;
              }

              rtb_Assignment_idx_2 = static_cast<float>(qY) * 3.14159274F +
                SwerveControl_B.s;
              if (static_cast<bool>(static_cast<int32_t>(std::abs
                    (SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i]
                     - rtb_Assignment_idx_2) > 11.0F) ^ 1)) {
                SwerveControl_B.cost = std::abs(rtb_Assignment_idx_2 - rtb_Sum);
                SwerveControl_B.continuity = std::abs(rtb_Assignment_idx_2 -
                  rtb_Assignment_idx_0);
                tied = (std::abs(SwerveControl_B.cost -
                                 SwerveControl_B.speed_limit) <= 1.0E-6F);
                if ((static_cast<bool>((SwerveControl_B.continuity <
                                        SwerveControl_B.best_continuity -
                                        1.0E-6F) & tied) | (SwerveControl_B.cost
                      < SwerveControl_B.speed_limit - 1.0E-6F)) || (tied && (std::
                      abs(SwerveControl_B.continuity -
                          SwerveControl_B.best_continuity) <= 1.0E-6F) && (std::
                      abs(rtb_Assignment_idx_2) < std::abs(rtb_Assignment_idx_1))))
                {
                  rtb_Assignment_idx_1 = rtb_Assignment_idx_2;
                  SwerveControl_B.b_step = qY;
                  SwerveControl_B.speed_limit = SwerveControl_B.cost;
                  SwerveControl_B.best_continuity = SwerveControl_B.continuity;
                }
              }
            }

            if ((std::abs
                 (SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i]
                  - SwerveControl_B.fastest) <= 11.0F) && (std::abs
                 (SwerveControl_B.fastest - rtb_Sum) -
                 SwerveControl_B.speed_limit < 0.0872664601F)) {
              rtb_Assignment_idx_1 = SwerveControl_B.fastest;
              SwerveControl_B.b_step = SwerveControl_B.continuing_k;
            }

            SwerveControl_B.k = 1;
            if (SwerveControl_B.b_step - ((SwerveControl_B.b_step >> 1) << 1) !=
                0) {
              SwerveControl_B.k = -1;
            }

            SwerveControl_DW.target[SwerveControl_B.b_i] = rtb_Assignment_idx_1;
            SwerveControl_B.s = std::abs(rtb_Assignment_idx_1 -
              SwerveControl_B.theta_actual[SwerveControl_B.b_i]);
            if (SwerveControl_B.s <= 0.0872664601F) {
              rtb_Assignment_idx_2 = 1.0F;
            } else if (SwerveControl_B.s >= 1.57079637F) {
              rtb_Assignment_idx_2 = 0.0F;
            } else {
              rtb_Assignment_idx_2 = std::cos((SwerveControl_B.s - 0.0872664601F)
                / 1.48352993F * 1.57079637F);
            }

            SwerveControl_B.s = std::fmin(std::fmax(mode * static_cast<float>
              (SwerveControl_B.k) * rtb_Assignment_idx_2 *
              SwerveControl_P.SwerveGearRatio /
              SwerveControl_P.SwerveWheelRadius,
              -SwerveControl_P.SwerveDriveMaxSpeed),
              SwerveControl_P.SwerveDriveMaxSpeed);
          }

          mode = SwerveControl_P.u_Swerve_Kinematics_DriveAccele * 0.001F;
          rtb_Sum = SwerveControl_DW.drive[SwerveControl_B.b_i];
          SwerveControl_DW.drive[SwerveControl_B.b_i] = std::fmin(std::fmax
            (SwerveControl_B.s - rtb_Sum, -mode), mode) + rtb_Sum;
          mode =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOff[SwerveControl_B.b_i]
            - SwerveControl_DW.target[SwerveControl_B.b_i];
          SwerveControl_B.s = SwerveControl_P.u_Swerve_Kinematics_SteerRate *
            0.001F;
          rtb_Assignment_idx_2 = SwerveControl_DW.position[SwerveControl_B.b_i];
          rtb_Sum = mode - rtb_Assignment_idx_2;
          if (std::abs(rtb_Sum) <= SwerveControl_B.s) {
            SwerveControl_DW.position[SwerveControl_B.b_i] = mode;
          } else {
            if (std::isnan(rtb_Sum)) {
              SwerveControl_B.fastest = (rtNaNF);
            } else if (rtb_Sum < 0.0F) {
              SwerveControl_B.fastest = -1.0F;
            } else {
              SwerveControl_B.fastest = (rtb_Sum > 0.0F);
            }

            SwerveControl_DW.position[SwerveControl_B.b_i] =
              SwerveControl_B.fastest * SwerveControl_B.s + rtb_Assignment_idx_2;
          }
        }
      }

      SwerveControl_B.raw_command[0] = SwerveControl_DW.position[0];
      SwerveControl_B.steer_ff[0] = (SwerveControl_DW.position[0] -
        SwerveControl_B.steer_ff[0]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.x[0] = SwerveControl_DW.drive[0];
      SwerveControl_B.raw_command[1] = SwerveControl_DW.position[1];
      SwerveControl_B.steer_ff[1] = (SwerveControl_DW.position[1] -
        SwerveControl_B.steer_ff[1]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.x[1] = SwerveControl_DW.drive[1];
      SwerveControl_B.raw_command[2] = SwerveControl_DW.position[2];
      SwerveControl_B.steer_ff[2] = (SwerveControl_DW.position[2] -
        SwerveControl_B.steer_ff[2]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.x[2] = SwerveControl_DW.drive[2];
      SwerveControl_B.raw_command[3] = SwerveControl_DW.position[3];
      SwerveControl_B.steer_ff[3] = (SwerveControl_DW.position[3] -
        SwerveControl_B.steer_ff[3]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.x[3] = SwerveControl_DW.drive[3];
      SwerveControl_B.ready = SwerveControl_DW.homed;
    }

    // End of MATLAB Function: '<S3>/Swerve Control'

    // MATLAB Function: '<S66>/Sync_Current_Calc' incorporates:
    //   Constant: '<S66>/Constant1'
    //   Constant: '<S66>/Constant2'
    //   Constant: '<S66>/Constant3'
    //   SignalConversion generated from: '<S112>/ SFunction '

    SwerveControl_B.y[0] = SwerveControl_B.xhat[0] - SwerveControl_B.x[0];
    SwerveControl_B.y[1] = SwerveControl_B.xhat_h[0] - SwerveControl_B.x[1];
    SwerveControl_B.y[2] = SwerveControl_B.xhat_b[0] - SwerveControl_B.x[2];
    SwerveControl_B.y[3] = SwerveControl_B.xhat_l[0] - SwerveControl_B.x[3];
    mode = (((SwerveControl_B.y[0] + SwerveControl_B.y[1]) + SwerveControl_B.y[2])
            + SwerveControl_B.y[3]) / 4.0F;
    SwerveControl_B.y[0] = std::fmin(std::fmax((SwerveControl_B.y[0] - mode) *
      static_cast<float>(-SwerveControl_P.Constant2_Value) / static_cast<float>
      (SwerveControl_P.Constant1_Value[0]), static_cast<float>
      (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.s = SwerveControl_B.x[0] * SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.theta_actual[0] = SwerveControl_B.s;

    // Sum: '<S67>/Diff' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //   UnitDelay: '<S67>/UD'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    rtb_Sum = SwerveControl_B.s - SwerveControl_DW.UD_DSTATE[0];

    // MATLAB Function: '<S66>/Sync_Current_Calc' incorporates:
    //   Constant: '<S66>/Constant1'
    //   Constant: '<S66>/Constant2'
    //   Constant: '<S66>/Constant3'

    SwerveControl_B.y[1] = std::fmin(std::fmax((SwerveControl_B.y[1] - mode) *
      static_cast<float>(-SwerveControl_P.Constant2_Value) / static_cast<float>
      (SwerveControl_P.Constant1_Value[1]), static_cast<float>
      (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.s = SwerveControl_B.x[1] * SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.theta_actual[1] = SwerveControl_B.s;

    // Sum: '<S67>/Diff' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //   UnitDelay: '<S67>/UD'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    rtb_Assignment_idx_0 = SwerveControl_B.s - SwerveControl_DW.UD_DSTATE[1];

    // SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.s = SwerveControl_B.x[2] * SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.theta_actual[2] = SwerveControl_B.s;

    // Sum: '<S67>/Diff' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //   UnitDelay: '<S67>/UD'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.fastest = SwerveControl_B.s - SwerveControl_DW.UD_DSTATE[2];

    // SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.s = SwerveControl_B.x[3] * SwerveControl_P.TSamp_WtEt;

    // DiscreteFilter: '<S61>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //   Sum: '<S67>/Diff'
    //   UnitDelay: '<S67>/UD'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    rtb_Sum = (rtb_Sum - SwerveControl_DW.DiscreteFilter_states[0] *
               SwerveControl_P.DiscreteFilter_DenCoef[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    rtb_Assignment_idx_2 = rtb_Sum;
    SwerveControl_B.DiscreteFilter[0] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;
    rtb_Sum = (rtb_Assignment_idx_0 - SwerveControl_P.DiscreteFilter_DenCoef[1] *
               SwerveControl_DW.DiscreteFilter_states[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    rtb_Assignment_idx_0 = rtb_Sum;
    SwerveControl_B.DiscreteFilter[1] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;
    rtb_Sum = (SwerveControl_B.fastest - SwerveControl_P.DiscreteFilter_DenCoef
               [1] * SwerveControl_DW.DiscreteFilter_states[2]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    rtb_Assignment_idx_1 = rtb_Sum;
    SwerveControl_B.DiscreteFilter[2] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;
    rtb_Sum = ((SwerveControl_B.s - SwerveControl_DW.UD_DSTATE[3]) -
               SwerveControl_P.DiscreteFilter_DenCoef[1] *
               SwerveControl_DW.DiscreteFilter_states[3]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.DiscreteFilter[3] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;

    // Sum: '<S68>/Sum' incorporates:
    //   DiscreteFilter: '<S61>/Discrete Filter'
    //   Gain: '<S61>/Gain'
    //   Gain: '<S74>/Gain'
    //   Gain: '<S74>/Gain1'
    //   Sum: '<S74>/Sum'
    //   Sum: '<S74>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.x[0] - SwerveControl_B.xhat[0])
      * SwerveControl_P.Gain_Gain_h - SwerveControl_B.xhat[1]) *
      SwerveControl_P.Gain1_Gain_b + SwerveControl_P.Gain_Gain_c5 *
      SwerveControl_B.DiscreteFilter[0]) + SwerveControl_B.y[0];

    // Saturate: '<S76>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat) {
      // Saturate: '<S76>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_UpperSat;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat) {
      // Saturate: '<S76>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_LowerSat;
    } else {
      // Saturate: '<S76>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S76>/Saturation'

    // Sum: '<S79>/Sum' incorporates:
    //   DiscreteFilter: '<S61>/Discrete Filter'
    //   Gain: '<S61>/Gain'
    //   Gain: '<S85>/Gain'
    //   Gain: '<S85>/Gain1'
    //   Sum: '<S85>/Sum'
    //   Sum: '<S85>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.x[1] - SwerveControl_B.xhat_h[0])
      * SwerveControl_P.Gain_Gain_e0 - SwerveControl_B.xhat_h[1]) *
      SwerveControl_P.Gain1_Gain_kq + SwerveControl_P.Gain_Gain_c5 *
      SwerveControl_B.DiscreteFilter[1]) + SwerveControl_B.y[1];

    // Saturate: '<S87>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat_h) {
      // Saturate: '<S87>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_UpperSat_h;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat_n)
    {
      // Saturate: '<S87>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_LowerSat_n;
    } else {
      // Saturate: '<S87>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S87>/Saturation'

    // Sum: '<S90>/Sum' incorporates:
    //   Constant: '<S66>/Constant1'
    //   Constant: '<S66>/Constant2'
    //   Constant: '<S66>/Constant3'
    //   DiscreteFilter: '<S61>/Discrete Filter'
    //   Gain: '<S61>/Gain'
    //   Gain: '<S96>/Gain'
    //   Gain: '<S96>/Gain1'
    //   MATLAB Function: '<S66>/Sync_Current_Calc'
    //   Sum: '<S96>/Sum'
    //   Sum: '<S96>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.x[2] - SwerveControl_B.xhat_b[0])
      * SwerveControl_P.Gain_Gain_i - SwerveControl_B.xhat_b[1]) *
      SwerveControl_P.Gain1_Gain_g + SwerveControl_P.Gain_Gain_c5 *
      SwerveControl_B.DiscreteFilter[2]) + std::fmin(std::fmax
      ((SwerveControl_B.y[2] - mode) * static_cast<float>
       (-SwerveControl_P.Constant2_Value) / static_cast<float>
       (SwerveControl_P.Constant1_Value[2]), static_cast<float>
       (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S98>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat_n) {
      // Saturate: '<S98>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_UpperSat_n;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat_m)
    {
      // Saturate: '<S98>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_LowerSat_m;
    } else {
      // Saturate: '<S98>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S98>/Saturation'

    // Sum: '<S101>/Sum' incorporates:
    //   Constant: '<S66>/Constant1'
    //   Constant: '<S66>/Constant2'
    //   Constant: '<S66>/Constant3'
    //   DiscreteFilter: '<S61>/Discrete Filter'
    //   Gain: '<S107>/Gain'
    //   Gain: '<S107>/Gain1'
    //   Gain: '<S61>/Gain'
    //   MATLAB Function: '<S66>/Sync_Current_Calc'
    //   Sum: '<S107>/Sum'
    //   Sum: '<S107>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.x[3] - SwerveControl_B.xhat_l[0])
      * SwerveControl_P.Gain_Gain_n - SwerveControl_B.xhat_l[1]) *
      SwerveControl_P.Gain1_Gain_e + SwerveControl_P.Gain_Gain_c5 *
      SwerveControl_B.DiscreteFilter[3]) + std::fmin(std::fmax
      ((SwerveControl_B.y[3] - mode) * static_cast<float>
       (-SwerveControl_P.Constant2_Value) / static_cast<float>
       (SwerveControl_P.Constant1_Value[3]), static_cast<float>
       (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S109>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat_o) {
      // Saturate: '<S109>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_UpperSat_o;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat_ny)
    {
      // Saturate: '<S109>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_LowerSat_ny;
    } else {
      // Saturate: '<S109>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S109>/Saturation'
    // Sum: '<S75>/Add1' incorporates:
    //   Gain: '<S75>/Gain2'
    //   UnitDelay: '<S75>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain_h[0] *
      SwerveControl_DW.UnitDelay_DSTATE[0] + SwerveControl_DW.UnitDelay_DSTATE[1]
      * SwerveControl_P.Gain2_Gain_h[2];
    mode = SwerveControl_DW.UnitDelay_DSTATE[0] * SwerveControl_P.Gain2_Gain_h[1]
      + SwerveControl_DW.UnitDelay_DSTATE[1] * SwerveControl_P.Gain2_Gain_h[3];

    // Update for UnitDelay: '<S75>/Unit Delay' incorporates:
    //   Delay: '<S68>/Delay'
    //   Gain: '<S75>/Gain2'
    //   Gain: '<S75>/Gain3'
    //   Gain: '<S75>/Gain4'
    //   Sum: '<S75>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[0] = (SwerveControl_P.Gain3_Gain_i[0] *
      SwerveControl_DW.Delay_DSTATE_b[0U] + SwerveControl_P.Gain4_Gain_d[0] *
      SwerveControl_B.Subtract) + SwerveControl_B.fastest;

    // Sum: '<S86>/Add1' incorporates:
    //   Gain: '<S86>/Gain2'
    //   UnitDelay: '<S86>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain_g[0] *
      SwerveControl_DW.UnitDelay_DSTATE_p[0] +
      SwerveControl_DW.UnitDelay_DSTATE_p[1] * SwerveControl_P.Gain2_Gain_g[2];

    // Update for UnitDelay: '<S75>/Unit Delay' incorporates:
    //   Delay: '<S68>/Delay'
    //   Gain: '<S75>/Gain2'
    //   Gain: '<S75>/Gain3'
    //   Gain: '<S75>/Gain4'
    //   Sum: '<S75>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[1] = (SwerveControl_DW.Delay_DSTATE_b[0U] *
      SwerveControl_P.Gain3_Gain_i[1] + SwerveControl_P.Gain4_Gain_d[1] *
      SwerveControl_B.Subtract) + mode;

    // Sum: '<S86>/Add1' incorporates:
    //   Gain: '<S86>/Gain2'
    //   UnitDelay: '<S86>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_p[0] *
      SwerveControl_P.Gain2_Gain_g[1] + SwerveControl_DW.UnitDelay_DSTATE_p[1] *
      SwerveControl_P.Gain2_Gain_g[3];

    // Update for UnitDelay: '<S86>/Unit Delay' incorporates:
    //   Delay: '<S79>/Delay'
    //   Gain: '<S86>/Gain2'
    //   Gain: '<S86>/Gain3'
    //   Gain: '<S86>/Gain4'
    //   Sum: '<S86>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[0] = (SwerveControl_P.Gain3_Gain_p[0] *
      SwerveControl_DW.Delay_DSTATE_g[0U] + SwerveControl_P.Gain4_Gain_c[0] *
      rtb_Subtract_jp) + SwerveControl_B.fastest;

    // Sum: '<S97>/Add1' incorporates:
    //   Gain: '<S97>/Gain2'
    //   UnitDelay: '<S97>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain_b[0] *
      SwerveControl_DW.UnitDelay_DSTATE_m[0] +
      SwerveControl_DW.UnitDelay_DSTATE_m[1] * SwerveControl_P.Gain2_Gain_b[2];

    // Update for UnitDelay: '<S86>/Unit Delay' incorporates:
    //   Delay: '<S79>/Delay'
    //   Gain: '<S86>/Gain2'
    //   Gain: '<S86>/Gain3'
    //   Gain: '<S86>/Gain4'
    //   Sum: '<S86>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[1] = (SwerveControl_DW.Delay_DSTATE_g[0U]
      * SwerveControl_P.Gain3_Gain_p[1] + SwerveControl_P.Gain4_Gain_c[1] *
      rtb_Subtract_jp) + mode;

    // Sum: '<S97>/Add1' incorporates:
    //   Gain: '<S97>/Gain2'
    //   UnitDelay: '<S97>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_m[0] *
      SwerveControl_P.Gain2_Gain_b[1] + SwerveControl_DW.UnitDelay_DSTATE_m[1] *
      SwerveControl_P.Gain2_Gain_b[3];

    // Update for UnitDelay: '<S97>/Unit Delay' incorporates:
    //   Delay: '<S90>/Delay'
    //   Gain: '<S97>/Gain2'
    //   Gain: '<S97>/Gain3'
    //   Gain: '<S97>/Gain4'
    //   Sum: '<S97>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[0] = (SwerveControl_P.Gain3_Gain_o[0] *
      SwerveControl_DW.Delay_DSTATE_l[0U] + SwerveControl_P.Gain4_Gain_g[0] *
      rtb_Subtract_g) + SwerveControl_B.fastest;

    // Sum: '<S108>/Add1' incorporates:
    //   Gain: '<S108>/Gain2'
    //   UnitDelay: '<S108>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain[0] *
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] * SwerveControl_P.Gain2_Gain[2];

    // Update for UnitDelay: '<S97>/Unit Delay' incorporates:
    //   Delay: '<S90>/Delay'
    //   Gain: '<S97>/Gain2'
    //   Gain: '<S97>/Gain3'
    //   Gain: '<S97>/Gain4'
    //   Sum: '<S97>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[1] = (SwerveControl_DW.Delay_DSTATE_l[0U]
      * SwerveControl_P.Gain3_Gain_o[1] + SwerveControl_P.Gain4_Gain_g[1] *
      rtb_Subtract_g) + mode;

    // Sum: '<S108>/Add1' incorporates:
    //   Gain: '<S108>/Gain2'
    //   UnitDelay: '<S108>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_mk[0] * SwerveControl_P.Gain2_Gain
      [1] + SwerveControl_DW.UnitDelay_DSTATE_mk[1] *
      SwerveControl_P.Gain2_Gain[3];

    // Update for UnitDelay: '<S108>/Unit Delay' incorporates:
    //   Delay: '<S101>/Delay'
    //   Gain: '<S108>/Gain2'
    //   Gain: '<S108>/Gain3'
    //   Gain: '<S108>/Gain4'
    //   Sum: '<S108>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_mk[0] = (SwerveControl_P.Gain3_Gain[0] *
      SwerveControl_DW.Delay_DSTATE[0U] + SwerveControl_P.Gain4_Gain[0] *
      rtb_Subtract_a) + SwerveControl_B.fastest;
    SwerveControl_DW.UnitDelay_DSTATE_mk[1] = (SwerveControl_DW.Delay_DSTATE[0U]
      * SwerveControl_P.Gain3_Gain[1] + SwerveControl_P.Gain4_Gain[1] *
      rtb_Subtract_a) + mode;

    // Update for UnitDelay: '<S1>/Ready_z1'
    SwerveControl_DW.Ready_z1_DSTATE = SwerveControl_B.ready;

    // Update for UnitDelay: '<S1>/PlannedTwist_z1'
    SwerveControl_DW.PlannedTwist_z1_DSTATE[0] = twist_planned_idx_0;
    SwerveControl_DW.PlannedTwist_z1_DSTATE[1] = twist_planned_idx_1;
    SwerveControl_DW.PlannedTwist_z1_DSTATE[2] = twist_planned_idx_2;

    // Update for UnitDelay: '<S67>/UD' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[0] = SwerveControl_B.theta_actual[0];

    // Update for DiscreteFilter: '<S61>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[0] = rtb_Assignment_idx_2;

    // Update for UnitDelay: '<S67>/UD' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[1] = SwerveControl_B.theta_actual[1];

    // Update for DiscreteFilter: '<S61>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[1] = rtb_Assignment_idx_0;

    // Update for UnitDelay: '<S67>/UD' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[2] = SwerveControl_B.theta_actual[2];

    // Update for DiscreteFilter: '<S61>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[2] = rtb_Assignment_idx_1;

    // Update for UnitDelay: '<S67>/UD' incorporates:
    //   SampleTimeMath: '<S67>/TSamp'
    //
    //  About '<S67>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S67>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[3] = SwerveControl_B.s;

    // Update for DiscreteFilter: '<S61>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[3] = rtb_Sum;

    // Update for Delay: '<S101>/Delay'
    SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_DW.Delay_DSTATE[1];
    SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_B.Saturation_f;

    // Update for Delay: '<S90>/Delay'
    SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_DW.Delay_DSTATE_l[1];
    SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_B.Saturation_e;

    // Update for Delay: '<S79>/Delay'
    SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_DW.Delay_DSTATE_g[1];
    SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_B.Saturation_p;

    // Update for Delay: '<S68>/Delay'
    SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_DW.Delay_DSTATE_b[1];
    SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_B.Saturation;
    srUpdateBC(SwerveControl_DW.Chassis_Control_Enabled_SubsysR);
  } else if (SwerveControl_DW.Chassis_Control_Enabled_MODE) {
    // Disable for Saturate: '<S76>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S87>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S98>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S109>/Saturation' incorporates:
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
  (&SwerveControl_M)->Sizes.checksums[0] = (1443223643U);
  (&SwerveControl_M)->Sizes.checksums[1] = (1769975557U);
  (&SwerveControl_M)->Sizes.checksums[2] = (3316441302U);
  (&SwerveControl_M)->Sizes.checksums[3] = (388202643U);

  {
    static const sysRanDType rtAlwaysEnabled{ SUBSYS_RAN_BC_ENABLE };

    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[8];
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
    systemRan[6] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysR;
    systemRan[7] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr((&SwerveControl_M)->extModeInfo,
      &(&SwerveControl_M)->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr((&SwerveControl_M)->extModeInfo, (&SwerveControl_M)
                        ->Sizes.checksums);
    rteiSetTPtr((&SwerveControl_M)->extModeInfo, rtmGetTPtr((&SwerveControl_M)));
  }

  // InitializeConditions for UnitDelay: '<S75>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[0] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S86>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[0] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S97>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[0] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S108>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S75>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[1] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S86>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[1] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S97>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[1] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S108>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S1>/Ready_z1'
  SwerveControl_DW.Ready_z1_DSTATE = SwerveControl_P.Ready_z1_InitialCondition;

  // InitializeConditions for UnitDelay: '<S1>/PlannedTwist_z1'
  SwerveControl_DW.PlannedTwist_z1_DSTATE[0] =
    SwerveControl_P.PlannedTwist_z1_InitialConditio;
  SwerveControl_DW.PlannedTwist_z1_DSTATE[1] =
    SwerveControl_P.PlannedTwist_z1_InitialConditio;
  SwerveControl_DW.PlannedTwist_z1_DSTATE[2] =
    SwerveControl_P.PlannedTwist_z1_InitialConditio;

  // InitializeConditions for UnitDelay: '<S67>/UD'
  //
  //  Block description for '<S67>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[0] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[0] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S67>/UD'
  //
  //  Block description for '<S67>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[1] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[1] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S67>/UD'
  //
  //  Block description for '<S67>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[2] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[2] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S67>/UD'
  //
  //  Block description for '<S67>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[3] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S61>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[3] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for Delay: '<S101>/Delay'
  SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S90>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S79>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S68>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_P.Delay_InitialCondition_d;

  // InitializeConditions for Delay: '<S101>/Delay'
  SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S90>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S79>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S68>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_P.Delay_InitialCondition_d;

  // SystemInitialize for Saturate: '<S76>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S87>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S98>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S109>/Saturation' incorporates:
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
