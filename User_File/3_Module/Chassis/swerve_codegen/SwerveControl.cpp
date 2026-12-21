//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.cpp
//
// Code generated for Simulink model 'SwerveControl'.
//
// Model version                  : 1.39
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Sun Dec 20 22:59:32 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex-M
// Code generation objectives:
//    1. Execution efficiency
//    2. RAM efficiency
// Validation result: Not run
//
#include "SwerveControl.h"
#include "SwerveControl_private.h"
#include <cmath>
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
  float rtb_Subtract;
  float rtb_Subtract_a;
  float rtb_Subtract_g;
  float rtb_Subtract_jp;
  float rtb_Sum;
  float twist_body_idx_0;
  float twist_body_idx_1;
  float twist_body_idx_2;
  float twist_planned_idx_0;
  float twist_planned_idx_1;
  float twist_planned_idx_2;
  int32_t qY;
  uint32_t qY_0;
  bool exitg1;
  bool heading_reset;
  bool tmp;
  bool y;

  // Reset subsysRan breadcrumbs
  srClearBC(SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC);

  // Outputs for Enabled SubSystem: '<Root>/Chassis_Control_Enabled' incorporates:
  //   EnablePort: '<S1>/Chassis_Input_Bus1'

  // Inport generated from: '<Root>/In Bus Element3'
  if (SwerveControl_U.Chassis_Input_Bus_enable) {
    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.Chassis_Control_Enabled_MODE) ^ 1))
    {
      // InitializeConditions for UnitDelay: '<S76>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[0] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S87>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[0] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S98>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[0] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S109>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S76>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[1] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S87>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[1] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S98>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[1] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S109>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S1>/Ready_z1'
      SwerveControl_DW.Ready_z1_DSTATE =
        SwerveControl_P.Ready_z1_InitialCondition;

      // InitializeConditions for UnitDelay: '<S1>/PlannedTwist_z1'
      SwerveControl_DW.PlannedTwist_z1_DSTATE[0] =
        SwerveControl_P.PlannedTwist_z1_InitialCondition;
      SwerveControl_DW.PlannedTwist_z1_DSTATE[1] =
        SwerveControl_P.PlannedTwist_z1_InitialCondition;
      SwerveControl_DW.PlannedTwist_z1_DSTATE[2] =
        SwerveControl_P.PlannedTwist_z1_InitialCondition;

      // InitializeConditions for UnitDelay: '<S68>/UD'
      //
      //  Block description for '<S68>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[0] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

      // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[0] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S68>/UD'
      //
      //  Block description for '<S68>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[1] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

      // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[1] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S68>/UD'
      //
      //  Block description for '<S68>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[2] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

      // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[2] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S68>/UD'
      //
      //  Block description for '<S68>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[3] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

      // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[3] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // SystemReset for MATLAB Function: '<S5>/Frame_StateMachine'
      SwerveControl_DW.active_not_empty = false;
      SwerveControl_DW.active = false;
      SwerveControl_DW.startup_wait = true;
      SwerveControl_DW.stable_ticks = 0U;

      // SystemReset for MATLAB Function: '<S2>/Heading_StateMachine'
      SwerveControl_DW.yaw_latch_not_empty = false;
      SwerveControl_DW.releasing = false;
      SwerveControl_DW.stable_ticks_a = 0U;

      // InitializeConditions for Delay: '<S102>/Delay'
      SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S91>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[0] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S80>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[0] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S69>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[0] =
        SwerveControl_P.Delay_InitialCondition_d;

      // SystemReset for MATLAB Function: '<S6>/Plan_Twist'
      SwerveControl_DW.velocity_world[0] = 0.0F;

      // InitializeConditions for Delay: '<S102>/Delay'
      SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S91>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[1] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S80>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[1] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S69>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[1] =
        SwerveControl_P.Delay_InitialCondition_d;

      // SystemReset for MATLAB Function: '<S6>/Plan_Twist'
      SwerveControl_DW.velocity_world[1] = 0.0F;
      SwerveControl_DW.yaw_rate = 0.0F;

      // SystemReset for MATLAB Function: '<S3>/Swerve Control'
      SwerveControl_DW.position_not_empty = false;
      SwerveControl_DW.Chassis_Control_Enabled_MODE = true;
    }

    // Sum: '<S76>/Subtract' incorporates:
    //   Gain: '<S76>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S76>/Unit Delay'

    rtb_Subtract = SwerveControl_U.Chassis_Input_Bus_dji_vel[0] -
      (SwerveControl_P.Gain_Gain[0] * SwerveControl_DW.UnitDelay_DSTATE[0] +
       SwerveControl_P.Gain_Gain[1] * SwerveControl_DW.UnitDelay_DSTATE[1]);

    // Sum: '<S76>/Add' incorporates:
    //   Gain: '<S76>/Gain1'
    //   UnitDelay: '<S76>/Unit Delay'

    SwerveControl_B.xhat[0] = SwerveControl_P.Gain1_Gain[0] * rtb_Subtract +
      SwerveControl_DW.UnitDelay_DSTATE[0];
    SwerveControl_B.xhat[1] = SwerveControl_P.Gain1_Gain[1] * rtb_Subtract +
      SwerveControl_DW.UnitDelay_DSTATE[1];

    // Sum: '<S87>/Subtract' incorporates:
    //   Gain: '<S87>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S87>/Unit Delay'

    rtb_Subtract_jp = SwerveControl_U.Chassis_Input_Bus_dji_vel[1] -
      (SwerveControl_P.Gain_Gain_e[0] * SwerveControl_DW.UnitDelay_DSTATE_p[0] +
       SwerveControl_P.Gain_Gain_e[1] * SwerveControl_DW.UnitDelay_DSTATE_p[1]);

    // Sum: '<S87>/Add' incorporates:
    //   Gain: '<S87>/Gain1'
    //   UnitDelay: '<S87>/Unit Delay'

    SwerveControl_B.xhat_h[0] = SwerveControl_P.Gain1_Gain_a[0] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[0];
    SwerveControl_B.xhat_h[1] = SwerveControl_P.Gain1_Gain_a[1] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[1];

    // Sum: '<S98>/Subtract' incorporates:
    //   Gain: '<S98>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S98>/Unit Delay'

    rtb_Subtract_g = SwerveControl_U.Chassis_Input_Bus_dji_vel[2] -
      (SwerveControl_P.Gain_Gain_o[0] * SwerveControl_DW.UnitDelay_DSTATE_m[0] +
       SwerveControl_P.Gain_Gain_o[1] * SwerveControl_DW.UnitDelay_DSTATE_m[1]);

    // Sum: '<S98>/Add' incorporates:
    //   Gain: '<S98>/Gain1'
    //   UnitDelay: '<S98>/Unit Delay'

    SwerveControl_B.xhat_b[0] = SwerveControl_P.Gain1_Gain_k[0] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[0];
    SwerveControl_B.xhat_b[1] = SwerveControl_P.Gain1_Gain_k[1] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[1];

    // Sum: '<S109>/Subtract' incorporates:
    //   Gain: '<S109>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S109>/Unit Delay'

    rtb_Subtract_a = SwerveControl_U.Chassis_Input_Bus_dji_vel[3] -
      (SwerveControl_P.Gain_Gain_c[0] * SwerveControl_DW.UnitDelay_DSTATE_mk[0]
       + SwerveControl_P.Gain_Gain_c[1] * SwerveControl_DW.UnitDelay_DSTATE_mk[1]);

    // Sum: '<S109>/Add' incorporates:
    //   Gain: '<S109>/Gain1'
    //   UnitDelay: '<S109>/Unit Delay'

    SwerveControl_B.c = SwerveControl_P.Gain1_Gain_aw[0] * rtb_Subtract_a +
      SwerveControl_DW.UnitDelay_DSTATE_mk[0];
    SwerveControl_B.xhat_l[0] = SwerveControl_B.c;

    // SignalConversion generated from: '<S4>/Mux1'
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [0] = SwerveControl_B.xhat[0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [2] = SwerveControl_B.xhat_h[0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [4] = SwerveControl_B.xhat_b[0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [6] = SwerveControl_B.c;

    // Sum: '<S109>/Add' incorporates:
    //   Gain: '<S109>/Gain1'
    //   UnitDelay: '<S109>/Unit Delay'

    SwerveControl_B.c = SwerveControl_P.Gain1_Gain_aw[1] * rtb_Subtract_a +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1];
    SwerveControl_B.xhat_l[1] = SwerveControl_B.c;

    // SignalConversion generated from: '<S4>/Mux1'
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [1] = SwerveControl_B.xhat[1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [3] = SwerveControl_B.xhat_h[1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [5] = SwerveControl_B.xhat_b[1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_
      [7] = SwerveControl_B.c;

    // MATLAB Function: '<S5>/Frame_StateMachine' incorporates:
    //   Inport generated from: '<Root>/In Bus Element2'
    //   Inport generated from: '<Root>/Field_Request'
    //   Inport generated from: '<Root>/In Bus Element5'
    //   Inport generated from: '<Root>/In Bus Element'
    //   Inport generated from: '<Root>/In Bus Element4'
    //   MATLAB Function: '<S2>/Heading_StateMachine'
    //   MATLAB Function: '<S6>/Plan_Twist'
    //   UnitDelay: '<S1>/PlannedTwist_z1'
    //   UnitDelay: '<S1>/Ready_z1'

    if (static_cast<bool>(static_cast<int32_t>(SwerveControl_DW.active_not_empty)
                          ^ 1)) {
      SwerveControl_DW.active_not_empty = true;
      SwerveControl_DW.yaw_ref = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.window_yaw = SwerveControl_U.Chassis_Input_Bus_yaw;
    }

    twist_body_idx_0 = 0.0F;
    twist_body_idx_1 = 0.0F;
    twist_body_idx_2 = 0.0F;
    heading_reset = false;
    tmp = static_cast<int32_t>(SwerveControl_DW.Ready_z1_DSTATE) ^ 1;
    if (tmp) {
      SwerveControl_DW.active = false;
      SwerveControl_DW.startup_wait =
        SwerveControl_U.Chassis_Input_Bus_field_requested;
      SwerveControl_DW.yaw_ref = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.stable_ticks = 0U;
      SwerveControl_DW.window_yaw = SwerveControl_U.Chassis_Input_Bus_yaw;
    } else {
      SwerveControl_DW.startup_wait =
        SwerveControl_U.Chassis_Input_Bus_field_requested &
        SwerveControl_DW.startup_wait;
      if (SwerveControl_U.Chassis_Input_Bus_field_requested !=
          SwerveControl_DW.active) {
        y = true;
        SwerveControl_B.k = 0;
        exitg1 = false;
        while ((!exitg1) && (SwerveControl_B.k < 3)) {
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_U.Chassis_Input_Bus_twist[SwerveControl_B.k]
                == 0.0F) ^ 1)) {
            y = false;
            exitg1 = true;
          } else {
            SwerveControl_B.k++;
          }
        }

        if (y) {
          if (rt_hypotf_snf(SwerveControl_DW.PlannedTwist_z1_DSTATE[0],
                            SwerveControl_DW.PlannedTwist_z1_DSTATE[1]) <= 0.02F)
          {
            if (std::abs(SwerveControl_DW.PlannedTwist_z1_DSTATE[2]) <= 0.02F) {
              SwerveControl_B.x_m[0] = (std::abs
                (SwerveControl_U.Chassis_Input_Bus_dji_vel[0]) *
                SwerveControl_P.SwerveWheelRadius /
                SwerveControl_P.SwerveGearRatio <= 0.05F);
              SwerveControl_B.x_m[1] = (std::abs
                (SwerveControl_U.Chassis_Input_Bus_dji_vel[1]) *
                SwerveControl_P.SwerveWheelRadius /
                SwerveControl_P.SwerveGearRatio <= 0.05F);
              SwerveControl_B.x_m[2] = (std::abs
                (SwerveControl_U.Chassis_Input_Bus_dji_vel[2]) *
                SwerveControl_P.SwerveWheelRadius /
                SwerveControl_P.SwerveGearRatio <= 0.05F);
              SwerveControl_B.x_m[3] = (std::abs
                (SwerveControl_U.Chassis_Input_Bus_dji_vel[3]) *
                SwerveControl_P.SwerveWheelRadius /
                SwerveControl_P.SwerveGearRatio <= 0.05F);
              SwerveControl_B.k = 0;
              exitg1 = false;
              while ((!exitg1) && (SwerveControl_B.k < 4)) {
                if (static_cast<bool>(static_cast<int32_t>
                                      (SwerveControl_B.x_m[SwerveControl_B.k]) ^
                                      1)) {
                  y = false;
                  exitg1 = true;
                } else {
                  SwerveControl_B.k++;
                }
              }

              y = (std::abs(SwerveControl_U.Chassis_Input_Bus_gyro_z) <= 0.08F)
                & y;
            } else {
              y = false;
            }
          } else {
            y = false;
          }
        }

        if (y) {
          if (SwerveControl_DW.stable_ticks == 0) {
            SwerveControl_DW.window_yaw = SwerveControl_U.Chassis_Input_Bus_yaw;
          }

          SwerveControl_B.fastest = SwerveControl_U.Chassis_Input_Bus_yaw -
            SwerveControl_DW.window_yaw;
          if (std::abs(rt_atan2f_snf(std::sin(SwerveControl_B.fastest), std::cos
                (SwerveControl_B.fastest))) > 0.02F) {
            SwerveControl_DW.stable_ticks = 0U;
            SwerveControl_DW.window_yaw = SwerveControl_U.Chassis_Input_Bus_yaw;
          } else {
            qY_0 = SwerveControl_DW.stable_ticks + 1U;
            if (SwerveControl_DW.stable_ticks + 1U > 65535U) {
              qY_0 = 65535U;
            }

            if (static_cast<uint16_t>(qY_0) <= 100) {
              SwerveControl_DW.stable_ticks = static_cast<uint16_t>(qY_0);
            } else {
              SwerveControl_DW.stable_ticks = 100U;
            }
          }
        } else {
          SwerveControl_DW.stable_ticks = 0U;
          SwerveControl_DW.window_yaw = SwerveControl_U.Chassis_Input_Bus_yaw;
        }

        if (SwerveControl_DW.stable_ticks >= 100) {
          SwerveControl_DW.active =
            SwerveControl_U.Chassis_Input_Bus_field_requested;
          if (SwerveControl_DW.active) {
            SwerveControl_DW.yaw_ref = SwerveControl_U.Chassis_Input_Bus_yaw;
          }

          SwerveControl_DW.startup_wait = false;
          SwerveControl_DW.stable_ticks = 0U;
          heading_reset = true;
        }
      } else {
        SwerveControl_DW.stable_ticks = 0U;
        SwerveControl_DW.window_yaw = SwerveControl_U.Chassis_Input_Bus_yaw;
      }

      if (static_cast<bool>(static_cast<int32_t>(SwerveControl_DW.startup_wait) ^
                            1)) {
        twist_body_idx_0 = SwerveControl_U.Chassis_Input_Bus_twist[0];
        twist_body_idx_1 = SwerveControl_U.Chassis_Input_Bus_twist[1];
        twist_body_idx_2 = SwerveControl_U.Chassis_Input_Bus_twist[2];
        if (SwerveControl_DW.active) {
          SwerveControl_B.angle = (SwerveControl_U.Chassis_Input_Bus_yaw -
            SwerveControl_DW.yaw_ref) + SwerveControl_U.Chassis_Input_Bus_gyro_z
            * SwerveControl_P.Command_Frame_TranslationLeadTime;
          SwerveControl_B.c = std::cos(SwerveControl_B.angle);
          SwerveControl_B.angle = std::sin(SwerveControl_B.angle);
          twist_body_idx_0 = SwerveControl_B.c *
            SwerveControl_U.Chassis_Input_Bus_twist[0] + SwerveControl_B.angle *
            SwerveControl_U.Chassis_Input_Bus_twist[1];
          twist_body_idx_1 = -SwerveControl_B.angle *
            SwerveControl_U.Chassis_Input_Bus_twist[0] + SwerveControl_B.c *
            SwerveControl_U.Chassis_Input_Bus_twist[1];
        }
      }
    }

    // End of MATLAB Function: '<S5>/Frame_StateMachine'

    // MATLAB Function: '<S2>/Heading_StateMachine' incorporates:
    //   Inport generated from: '<Root>/In Bus Element5'
    //   Inport generated from: '<Root>/In Bus Element4'
    //   UnitDelay: '<S1>/PlannedTwist_z1'

    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.yaw_latch_not_empty) ^ 1)) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.yaw_latch_not_empty = true;
    }

    SwerveControl_B.c = 2.0F;
    SwerveControl_B.angle = 0.0F;
    if (static_cast<bool>(tmp | heading_reset)) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.releasing = false;
      SwerveControl_DW.stable_ticks_a = 0U;
    } else if (std::abs(twist_body_idx_2) > 0.001F) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      SwerveControl_DW.releasing = true;
      SwerveControl_DW.stable_ticks_a = 0U;
      SwerveControl_B.c = 1.0F;
    } else if (SwerveControl_DW.releasing) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
      if (std::abs(SwerveControl_DW.PlannedTwist_z1_DSTATE[2]) <= 0.01F) {
        if (std::abs(SwerveControl_U.Chassis_Input_Bus_gyro_z) <= 0.05F) {
          qY_0 = SwerveControl_DW.stable_ticks_a + 1U;
          if (SwerveControl_DW.stable_ticks_a + 1U > 65535U) {
            qY_0 = 65535U;
          }

          if (static_cast<uint16_t>(qY_0) <= 50) {
            SwerveControl_DW.stable_ticks_a = static_cast<uint16_t>(qY_0);
          } else {
            SwerveControl_DW.stable_ticks_a = 50U;
          }
        } else {
          SwerveControl_DW.stable_ticks_a = 0U;
        }
      } else {
        SwerveControl_DW.stable_ticks_a = 0U;
      }

      SwerveControl_DW.releasing = (SwerveControl_DW.stable_ticks_a < 50);
    } else if (twist_body_idx_0 * twist_body_idx_0 + twist_body_idx_1 *
               twist_body_idx_1 <= 2.5E-5F) {
      SwerveControl_DW.yaw_latch = SwerveControl_U.Chassis_Input_Bus_yaw;
    } else {
      SwerveControl_B.c = 3.0F;
      SwerveControl_B.angle = SwerveControl_DW.yaw_latch -
        SwerveControl_U.Chassis_Input_Bus_yaw;
      if (SwerveControl_B.angle > 3.14159274F) {
        SwerveControl_B.angle -= 6.28318548F;
      } else if (SwerveControl_B.angle < -3.14159274F) {
        SwerveControl_B.angle += 6.28318548F;
      }
    }

    SwerveControl_B.target_yaw = SwerveControl_DW.yaw_latch;

    // MultiPortSwitch: '<S2>/Mode_Wz_Switch' incorporates:
    //   Constant: '<S2>/Constant'

    switch (static_cast<int32_t>(SwerveControl_B.c)) {
     case 1:
      rtb_Sum = twist_body_idx_2;
      break;

     case 2:
      rtb_Sum = SwerveControl_P.Constant_Value;
      break;

     default:
      // DeadZone: '<S2>/Dead Zone' incorporates:
      //   MATLAB Function: '<S2>/Heading_StateMachine'

      if (SwerveControl_B.angle > SwerveControl_P.DeadZone_End) {
        SwerveControl_B.fastest = SwerveControl_B.angle -
          SwerveControl_P.DeadZone_End;
      } else if (SwerveControl_B.angle >= SwerveControl_P.DeadZone_Start) {
        SwerveControl_B.fastest = 0.0F;
      } else {
        SwerveControl_B.fastest = SwerveControl_B.angle -
          SwerveControl_P.DeadZone_Start;
      }

      // Gain: '<S48>/Proportional Gain' incorporates:
      //   DeadZone: '<S2>/Dead Zone'

      rtb_Sum = SwerveControl_P.PIDController_P * SwerveControl_B.fastest;

      // Saturate: '<S50>/Saturation'
      if (rtb_Sum > SwerveControl_P.PIDController_UpperSaturationLimit) {
        rtb_Sum = SwerveControl_P.PIDController_UpperSaturationLimit;
      } else if (rtb_Sum < SwerveControl_P.PIDController_LowerSaturationLimit) {
        rtb_Sum = SwerveControl_P.PIDController_LowerSaturationLimit;
      }

      // End of Saturate: '<S50>/Saturation'
      break;
    }

    // End of MultiPortSwitch: '<S2>/Mode_Wz_Switch'

    // Assignment: '<S2>/Assignment'
    twist_body_idx_2 = rtb_Sum;

    // MATLAB Function: '<S6>/Plan_Twist' incorporates:
    //   Assignment: '<S2>/Assignment'
    //   Inport generated from: '<Root>/In Bus Element4'
    //   SignalConversion generated from: '<S2>/Assignment'

    twist_planned_idx_0 = 0.0F;
    twist_planned_idx_1 = 0.0F;
    twist_planned_idx_2 = 0.0F;
    if (tmp) {
      SwerveControl_DW.velocity_world[0] = 0.0F;
      SwerveControl_DW.velocity_world[1] = 0.0F;
      SwerveControl_DW.yaw_rate = 0.0F;
    } else {
      SwerveControl_B.c = std::cos(SwerveControl_U.Chassis_Input_Bus_yaw);
      SwerveControl_B.angle = std::sin(SwerveControl_U.Chassis_Input_Bus_yaw);
      SwerveControl_B.speed_limit = 0.5F * SwerveControl_P.SwerveChassisLength;
      SwerveControl_B.x[0] = SwerveControl_B.speed_limit;
      SwerveControl_B.x[2] = -SwerveControl_B.speed_limit;
      SwerveControl_B.speed_limit = 0.5F * SwerveControl_P.SwerveChassisWidth;
      SwerveControl_B.y[0] = SwerveControl_B.speed_limit;
      SwerveControl_B.y[1] = -SwerveControl_B.speed_limit;
      SwerveControl_B.best_continuity = rtb_Sum * SwerveControl_B.x[0] +
        twist_body_idx_1;
      twist_planned_idx_0 = twist_body_idx_0 - rtb_Sum *
        -SwerveControl_B.speed_limit;
      twist_planned_idx_1 = twist_body_idx_0 - rtb_Sum *
        SwerveControl_B.speed_limit;
      twist_planned_idx_2 = rtb_Sum * SwerveControl_B.x[2] + twist_body_idx_1;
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
        twist_body_idx_0 *= rtb_Sum;
        twist_body_idx_1 *= rtb_Sum;
        twist_body_idx_2 *= rtb_Sum;
      }

      twist_planned_idx_0 = (SwerveControl_B.c * twist_body_idx_0 -
        SwerveControl_B.angle * twist_body_idx_1) -
        SwerveControl_DW.velocity_world[0];
      twist_planned_idx_1 = (SwerveControl_B.angle * twist_body_idx_0 +
        SwerveControl_B.c * twist_body_idx_1) - SwerveControl_DW.velocity_world
        [1];
      rtb_Sum = twist_body_idx_2 - SwerveControl_DW.yaw_rate;
      SwerveControl_B.fastest = SwerveControl_B.c * twist_planned_idx_0 +
        SwerveControl_B.angle * twist_planned_idx_1;
      twist_body_idx_2 = -SwerveControl_B.angle * twist_planned_idx_0 +
        SwerveControl_B.c * twist_planned_idx_1;
      twist_planned_idx_2 = rtb_Sum * SwerveControl_B.x[0] + twist_body_idx_2;
      twist_body_idx_0 = SwerveControl_B.fastest - rtb_Sum * SwerveControl_B.y[1];
      SwerveControl_B.fastest -= rtb_Sum * SwerveControl_B.y[0];
      twist_body_idx_2 += rtb_Sum * SwerveControl_B.x[2];
      SwerveControl_B.speed_limit = std::fmax(std::fmax(std::fmax(std::fmax(0.0F,
        rt_hypotf_snf(SwerveControl_B.fastest, twist_planned_idx_2)),
        rt_hypotf_snf(twist_body_idx_0, twist_planned_idx_2)), rt_hypotf_snf
        (twist_body_idx_0, twist_body_idx_2)), rt_hypotf_snf
        (SwerveControl_B.fastest, twist_body_idx_2));
      SwerveControl_B.fastest = std::fmax(0.0F,
        SwerveControl_P.Twist_Planner_AccelerationLimit) * 0.001F;
      twist_body_idx_2 = 1.0F;
      if (SwerveControl_B.speed_limit > SwerveControl_B.fastest) {
        twist_body_idx_2 = SwerveControl_B.fastest / SwerveControl_B.speed_limit;
      }

      SwerveControl_DW.velocity_world[0] += twist_body_idx_2 *
        twist_planned_idx_0;
      SwerveControl_DW.velocity_world[1] += twist_body_idx_2 *
        twist_planned_idx_1;
      SwerveControl_DW.yaw_rate += twist_body_idx_2 * rtb_Sum;
      twist_planned_idx_0 = SwerveControl_B.c * SwerveControl_DW.velocity_world
        [0] + SwerveControl_B.angle * SwerveControl_DW.velocity_world[1];
      twist_planned_idx_1 = -SwerveControl_B.angle *
        SwerveControl_DW.velocity_world[0] + SwerveControl_B.c *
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
      SwerveControl_B.drive_ref[0] = 0.0F;
      SwerveControl_DW.position[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos[1];
      SwerveControl_DW.target[1] = 0.0F;
      SwerveControl_DW.holding[1] = true;
      SwerveControl_DW.drive[1] = 0.0F;
      SwerveControl_B.raw_command[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [1];
      SwerveControl_B.steer_ff[1] = 0.0F;
      SwerveControl_B.drive_ref[1] = 0.0F;
      SwerveControl_DW.position[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos[2];
      SwerveControl_DW.target[2] = 0.0F;
      SwerveControl_DW.holding[2] = true;
      SwerveControl_DW.drive[2] = 0.0F;
      SwerveControl_B.raw_command[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [2];
      SwerveControl_B.steer_ff[2] = 0.0F;
      SwerveControl_B.drive_ref[2] = 0.0F;
      SwerveControl_DW.position[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos[3];
      SwerveControl_DW.target[3] = 0.0F;
      SwerveControl_DW.holding[3] = true;
      SwerveControl_DW.drive[3] = 0.0F;
      SwerveControl_B.raw_command[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos
        [3];
      SwerveControl_B.steer_ff[3] = 0.0F;
      SwerveControl_B.drive_ref[3] = 0.0F;
      SwerveControl_B.ready = false;
    } else {
      SwerveControl_B.steer_ff[0] = SwerveControl_DW.position[0];
      SwerveControl_B.theta_actual[0] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[0] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[0]);
      SwerveControl_B.steer_ff[1] = SwerveControl_DW.position[1];
      SwerveControl_B.theta_actual[1] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[1] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[1]);
      SwerveControl_B.steer_ff[2] = SwerveControl_DW.position[2];
      SwerveControl_B.theta_actual[2] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[2] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[2]);
      SwerveControl_B.steer_ff[3] = SwerveControl_DW.position[3];
      SwerveControl_B.theta_actual[3] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[3] -
          SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[3]);
      if (static_cast<bool>(static_cast<int32_t>(SwerveControl_DW.homed) ^ 1)) {
        SwerveControl_B.best_continuity =
          SwerveControl_P.u_Swerve_Kinematics_HomeRate * 0.001F;
        SwerveControl_B.c = SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[0]
          - SwerveControl_DW.position[0];
        if (std::abs(SwerveControl_B.c) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[0] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[0];
        } else {
          if (std::isnan(SwerveControl_B.c)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (SwerveControl_B.c < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (SwerveControl_B.c > 0.0F);
          }

          SwerveControl_DW.position[0] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        SwerveControl_B.c = SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[1]
          - SwerveControl_DW.position[1];
        if (std::abs(SwerveControl_B.c) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[1] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[1];
        } else {
          if (std::isnan(SwerveControl_B.c)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (SwerveControl_B.c < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (SwerveControl_B.c > 0.0F);
          }

          SwerveControl_DW.position[1] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        SwerveControl_B.c = SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[2]
          - SwerveControl_DW.position[2];
        if (std::abs(SwerveControl_B.c) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[2] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[2];
        } else {
          if (std::isnan(SwerveControl_B.c)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (SwerveControl_B.c < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (SwerveControl_B.c > 0.0F);
          }

          SwerveControl_DW.position[2] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        SwerveControl_B.c = SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[3]
          - SwerveControl_DW.position[3];
        if (std::abs(SwerveControl_B.c) <= SwerveControl_B.best_continuity) {
          SwerveControl_DW.position[3] =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[3];
        } else {
          if (std::isnan(SwerveControl_B.c)) {
            SwerveControl_B.fastest = (rtNaNF);
          } else if (SwerveControl_B.c < 0.0F) {
            SwerveControl_B.fastest = -1.0F;
          } else {
            SwerveControl_B.fastest = (SwerveControl_B.c > 0.0F);
          }

          SwerveControl_DW.position[3] += SwerveControl_B.fastest *
            SwerveControl_B.best_continuity;
        }

        y = true;
        SwerveControl_B.k = 0;
        exitg1 = false;
        while ((!exitg1) && (SwerveControl_B.k < 4)) {
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.position[SwerveControl_B.k] ==
                SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[SwerveControl_B.k])
                                ^ 1)) {
            y = false;
            exitg1 = true;
          } else {
            SwerveControl_B.k++;
          }
        }

        if (y) {
          SwerveControl_B.y[0] = std::abs(SwerveControl_B.theta_actual[0]);
          SwerveControl_B.y[1] = std::abs(SwerveControl_B.theta_actual[1]);
          SwerveControl_B.y[2] = std::abs(SwerveControl_B.theta_actual[2]);
          SwerveControl_B.y[3] = std::abs(SwerveControl_B.theta_actual[3]);
          heading_reset = true;
          SwerveControl_B.k = 0;
          exitg1 = false;
          while ((!exitg1) && (SwerveControl_B.k < 4)) {
            if (static_cast<bool>(static_cast<int32_t>
                                  (SwerveControl_B.y[SwerveControl_B.k] <=
                                   SwerveControl_P.u_Swerve_Kinematics_HomeTolerance)
                                  ^ 1)) {
              heading_reset = false;
              exitg1 = true;
            } else {
              SwerveControl_B.k++;
            }
          }

          if (heading_reset) {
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
          (SwerveControl_P.u_Swerve_Kinematics_HomeDwellTime / 0.001F));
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
        SwerveControl_B.c = -SwerveControl_P.SwerveChassisLength / 2.0F;
        SwerveControl_B.x[2] = SwerveControl_B.c;
        SwerveControl_B.x[3] = SwerveControl_B.c;
        SwerveControl_B.y[0] = SwerveControl_P.SwerveChassisWidth / 2.0F;
        SwerveControl_B.c = -SwerveControl_P.SwerveChassisWidth / 2.0F;
        SwerveControl_B.y[1] = SwerveControl_B.c;
        SwerveControl_B.y[2] = SwerveControl_B.c;
        SwerveControl_B.y[3] = SwerveControl_P.SwerveChassisWidth / 2.0F;
        for (SwerveControl_B.b_i = 0; SwerveControl_B.b_i < 4;
             SwerveControl_B.b_i++) {
          rtb_Sum = twist_planned_idx_0 - twist_planned_idx_2 *
            SwerveControl_B.y[SwerveControl_B.b_i];
          SwerveControl_B.speed_limit = twist_planned_idx_2 *
            SwerveControl_B.x[SwerveControl_B.b_i] + twist_planned_idx_1;
          SwerveControl_B.c = rt_hypotf_snf(rtb_Sum, SwerveControl_B.speed_limit);
          if (SwerveControl_B.c <= 0.01F) {
            SwerveControl_DW.holding[SwerveControl_B.b_i] = true;
          } else if (SwerveControl_B.c >= 0.02F) {
            SwerveControl_DW.holding[SwerveControl_B.b_i] = false;
          }

          SwerveControl_B.angle = 0.0F;
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.holding[SwerveControl_B.b_i]) ^
                                1)) {
            SwerveControl_B.angle = rt_atan2f_snf(SwerveControl_B.speed_limit,
              rtb_Sum);
            SwerveControl_B.fastest =
              SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[SwerveControl_B.b_i];
            rtb_Sum = SwerveControl_B.fastest -
              SwerveControl_DW.position[SwerveControl_B.b_i];
            twist_body_idx_0 = SwerveControl_DW.target[SwerveControl_B.b_i];
            SwerveControl_B.fastest = std::round((SwerveControl_B.fastest -
              SwerveControl_B.angle) / 3.14159274F);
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
            twist_body_idx_1 = (rtInfF);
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

              twist_body_idx_2 = static_cast<float>(qY) * 3.14159274F +
                SwerveControl_B.angle;
              SwerveControl_B.speed_limit = std::abs(twist_body_idx_2 -
                twist_body_idx_0);
              if ((SwerveControl_B.speed_limit < twist_body_idx_1 - 1.0E-6F) ||
                  ((std::abs(SwerveControl_B.speed_limit - twist_body_idx_1) <=
                    1.0E-6F) && (std::abs(twist_body_idx_2) < std::abs
                                 (SwerveControl_B.fastest)))) {
                SwerveControl_B.fastest = twist_body_idx_2;
                SwerveControl_B.continuing_k = qY;
                twist_body_idx_1 = SwerveControl_B.speed_limit;
              }
            }

            twist_body_idx_1 = 0.0F;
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

              twist_body_idx_2 = static_cast<float>(qY) * 3.14159274F +
                SwerveControl_B.angle;
              if (static_cast<bool>(static_cast<int32_t>(std::abs
                    (SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[SwerveControl_B.b_i]
                     - twist_body_idx_2) > 11.0F) ^ 1)) {
                SwerveControl_B.cost = std::abs(twist_body_idx_2 - rtb_Sum);
                SwerveControl_B.continuity = std::abs(twist_body_idx_2 -
                  twist_body_idx_0);
                heading_reset = (std::abs(SwerveControl_B.cost -
                  SwerveControl_B.speed_limit) <= 1.0E-6F);
                if ((static_cast<bool>((SwerveControl_B.continuity <
                                        SwerveControl_B.best_continuity -
                                        1.0E-6F) & heading_reset) |
                     (SwerveControl_B.cost < SwerveControl_B.speed_limit -
                      1.0E-6F)) || (heading_reset && (std::abs
                      (SwerveControl_B.continuity -
                       SwerveControl_B.best_continuity) <= 1.0E-6F) && (std::abs
                      (twist_body_idx_2) < std::abs(twist_body_idx_1)))) {
                  twist_body_idx_1 = twist_body_idx_2;
                  SwerveControl_B.b_step = qY;
                  SwerveControl_B.speed_limit = SwerveControl_B.cost;
                  SwerveControl_B.best_continuity = SwerveControl_B.continuity;
                }
              }
            }

            if ((std::abs
                 (SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[SwerveControl_B.b_i]
                  - SwerveControl_B.fastest) <= 11.0F) && (std::abs
                 (SwerveControl_B.fastest - rtb_Sum) -
                 SwerveControl_B.speed_limit < 0.0872664601F)) {
              twist_body_idx_1 = SwerveControl_B.fastest;
              SwerveControl_B.b_step = SwerveControl_B.continuing_k;
            }

            SwerveControl_B.k = 1;
            if (SwerveControl_B.b_step - ((SwerveControl_B.b_step >> 1) << 1) !=
                0) {
              SwerveControl_B.k = -1;
            }

            SwerveControl_DW.target[SwerveControl_B.b_i] = twist_body_idx_1;
            SwerveControl_B.angle = std::abs(twist_body_idx_1 -
              SwerveControl_B.theta_actual[SwerveControl_B.b_i]);
            if (SwerveControl_B.angle <= 0.0872664601F) {
              twist_body_idx_2 = 1.0F;
            } else if (SwerveControl_B.angle >= 1.57079637F) {
              twist_body_idx_2 = 0.0F;
            } else {
              twist_body_idx_2 = std::cos((SwerveControl_B.angle - 0.0872664601F)
                / 1.48352993F * 1.57079637F);
            }

            SwerveControl_B.angle = std::fmin(std::fmax(SwerveControl_B.c *
              static_cast<float>(SwerveControl_B.k) * twist_body_idx_2 *
              SwerveControl_P.SwerveGearRatio /
              SwerveControl_P.SwerveWheelRadius,
              -SwerveControl_P.SwerveDriveMaxSpeed),
              SwerveControl_P.SwerveDriveMaxSpeed);
          }

          SwerveControl_B.c =
            SwerveControl_P.u_Swerve_Kinematics_DriveAcceleration * 0.001F;
          rtb_Sum = SwerveControl_DW.drive[SwerveControl_B.b_i];
          SwerveControl_DW.drive[SwerveControl_B.b_i] = std::fmin(std::fmax
            (SwerveControl_B.angle - rtb_Sum, -SwerveControl_B.c),
            SwerveControl_B.c) + rtb_Sum;
          SwerveControl_B.c =
            SwerveControl_P.u_Swerve_Kinematics_SteeringOffset[SwerveControl_B.b_i]
            - SwerveControl_DW.target[SwerveControl_B.b_i];
          SwerveControl_B.angle = SwerveControl_P.u_Swerve_Kinematics_SteerRate *
            0.001F;
          twist_body_idx_2 = SwerveControl_DW.position[SwerveControl_B.b_i];
          rtb_Sum = SwerveControl_B.c - twist_body_idx_2;
          if (std::abs(rtb_Sum) <= SwerveControl_B.angle) {
            SwerveControl_DW.position[SwerveControl_B.b_i] = SwerveControl_B.c;
          } else {
            if (std::isnan(rtb_Sum)) {
              SwerveControl_B.fastest = (rtNaNF);
            } else if (rtb_Sum < 0.0F) {
              SwerveControl_B.fastest = -1.0F;
            } else {
              SwerveControl_B.fastest = (rtb_Sum > 0.0F);
            }

            SwerveControl_DW.position[SwerveControl_B.b_i] =
              SwerveControl_B.fastest * SwerveControl_B.angle + twist_body_idx_2;
          }
        }
      }

      SwerveControl_B.raw_command[0] = SwerveControl_DW.position[0];
      SwerveControl_B.steer_ff[0] = (SwerveControl_DW.position[0] -
        SwerveControl_B.steer_ff[0]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.drive_ref[0] = SwerveControl_DW.drive[0];
      SwerveControl_B.raw_command[1] = SwerveControl_DW.position[1];
      SwerveControl_B.steer_ff[1] = (SwerveControl_DW.position[1] -
        SwerveControl_B.steer_ff[1]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.drive_ref[1] = SwerveControl_DW.drive[1];
      SwerveControl_B.raw_command[2] = SwerveControl_DW.position[2];
      SwerveControl_B.steer_ff[2] = (SwerveControl_DW.position[2] -
        SwerveControl_B.steer_ff[2]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.drive_ref[2] = SwerveControl_DW.drive[2];
      SwerveControl_B.raw_command[3] = SwerveControl_DW.position[3];
      SwerveControl_B.steer_ff[3] = (SwerveControl_DW.position[3] -
        SwerveControl_B.steer_ff[3]) *
        SwerveControl_P.u_Swerve_Kinematics_SteerFFGain / 0.001F;
      SwerveControl_B.drive_ref[3] = SwerveControl_DW.drive[3];
      SwerveControl_B.ready = SwerveControl_DW.homed;
    }

    // End of MATLAB Function: '<S3>/Swerve Control'

    // MATLAB Function: '<S67>/Sync_Current_Calc' incorporates:
    //   Constant: '<S67>/Constant1'
    //   Constant: '<S67>/Constant2'
    //   Constant: '<S67>/Constant3'
    //   SignalConversion generated from: '<S113>/ SFunction '

    SwerveControl_B.x[0] = SwerveControl_B.xhat[0] - SwerveControl_B.drive_ref[0];
    SwerveControl_B.x[1] = SwerveControl_B.xhat_h[0] -
      SwerveControl_B.drive_ref[1];
    SwerveControl_B.x[2] = SwerveControl_B.xhat_b[0] -
      SwerveControl_B.drive_ref[2];
    SwerveControl_B.x[3] = SwerveControl_B.xhat_l[0] -
      SwerveControl_B.drive_ref[3];
    SwerveControl_B.c = (((SwerveControl_B.x[0] + SwerveControl_B.x[1]) +
                          SwerveControl_B.x[2]) + SwerveControl_B.x[3]) / 4.0F;
    SwerveControl_B.x[0] = std::fmin(std::fmax((SwerveControl_B.x[0] -
      SwerveControl_B.c) * static_cast<float>(-SwerveControl_P.Constant2_Value) /
      static_cast<float>(SwerveControl_P.Constant1_Value[0]), static_cast<float>
      (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.angle = SwerveControl_B.drive_ref[0] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.y[0] = SwerveControl_B.angle;

    // DiscreteFilter: '<S62>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //   Sum: '<S68>/Diff'
    //   UnitDelay: '<S68>/UD'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    rtb_Sum = ((SwerveControl_B.angle - SwerveControl_DW.UD_DSTATE[0]) -
               SwerveControl_DW.DiscreteFilter_states[0] *
               SwerveControl_P.DiscreteFilter_DenCoef[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    twist_body_idx_2 = rtb_Sum;
    SwerveControl_B.DiscreteFilter[0] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;

    // SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.angle = SwerveControl_B.drive_ref[1] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.y[1] = SwerveControl_B.angle;

    // DiscreteFilter: '<S62>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //   Sum: '<S68>/Diff'
    //   UnitDelay: '<S68>/UD'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    rtb_Sum = ((SwerveControl_B.angle - SwerveControl_DW.UD_DSTATE[1]) -
               SwerveControl_P.DiscreteFilter_DenCoef[1] *
               SwerveControl_DW.DiscreteFilter_states[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    twist_body_idx_0 = rtb_Sum;
    SwerveControl_B.DiscreteFilter[1] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;

    // SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.angle = SwerveControl_B.drive_ref[2] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.y[2] = SwerveControl_B.angle;

    // DiscreteFilter: '<S62>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //   Sum: '<S68>/Diff'
    //   UnitDelay: '<S68>/UD'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    rtb_Sum = ((SwerveControl_B.angle - SwerveControl_DW.UD_DSTATE[2]) -
               SwerveControl_P.DiscreteFilter_DenCoef[1] *
               SwerveControl_DW.DiscreteFilter_states[2]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    twist_body_idx_1 = rtb_Sum;
    SwerveControl_B.DiscreteFilter[2] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;

    // SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.angle = SwerveControl_B.drive_ref[3] *
      SwerveControl_P.TSamp_WtEt;

    // DiscreteFilter: '<S62>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //   Sum: '<S68>/Diff'
    //   UnitDelay: '<S68>/UD'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    rtb_Sum = ((SwerveControl_B.angle - SwerveControl_DW.UD_DSTATE[3]) -
               SwerveControl_P.DiscreteFilter_DenCoef[1] *
               SwerveControl_DW.DiscreteFilter_states[3]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.DiscreteFilter[3] = SwerveControl_P.DiscreteFilter_NumCoef *
      rtb_Sum;

    // Sum: '<S69>/Sum' incorporates:
    //   DiscreteFilter: '<S62>/Discrete Filter'
    //   Gain: '<S62>/Gain'
    //   Gain: '<S75>/Gain'
    //   Gain: '<S75>/Gain1'
    //   Sum: '<S75>/Sum'
    //   Sum: '<S75>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.drive_ref[0] -
      SwerveControl_B.xhat[0]) * SwerveControl_P.Gain_Gain_h -
      SwerveControl_B.xhat[1]) * SwerveControl_P.Gain1_Gain_b +
      SwerveControl_P.Gain_Gain_c5 * SwerveControl_B.DiscreteFilter[0]) +
      SwerveControl_B.x[0];

    // Saturate: '<S77>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat) {
      // Saturate: '<S77>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_UpperSat;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat) {
      // Saturate: '<S77>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_LowerSat;
    } else {
      // Saturate: '<S77>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S77>/Saturation'

    // Sum: '<S80>/Sum' incorporates:
    //   Constant: '<S67>/Constant1'
    //   Constant: '<S67>/Constant2'
    //   Constant: '<S67>/Constant3'
    //   DiscreteFilter: '<S62>/Discrete Filter'
    //   Gain: '<S62>/Gain'
    //   Gain: '<S86>/Gain'
    //   Gain: '<S86>/Gain1'
    //   MATLAB Function: '<S67>/Sync_Current_Calc'
    //   Sum: '<S86>/Sum'
    //   Sum: '<S86>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.drive_ref[1] -
      SwerveControl_B.xhat_h[0]) * SwerveControl_P.Gain_Gain_e0 -
      SwerveControl_B.xhat_h[1]) * SwerveControl_P.Gain1_Gain_kq +
      SwerveControl_P.Gain_Gain_c5 * SwerveControl_B.DiscreteFilter[1]) + std::
      fmin(std::fmax((SwerveControl_B.x[1] - SwerveControl_B.c) * static_cast<
                     float>(-SwerveControl_P.Constant2_Value) / static_cast<
                     float>(SwerveControl_P.Constant1_Value[1]), static_cast<
                     float>(-SwerveControl_P.Constant3_Value)), static_cast<
           float>(SwerveControl_P.Constant3_Value));

    // Saturate: '<S88>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat_h) {
      // Saturate: '<S88>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_UpperSat_h;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat_n)
    {
      // Saturate: '<S88>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_LowerSat_n;
    } else {
      // Saturate: '<S88>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S88>/Saturation'

    // Sum: '<S91>/Sum' incorporates:
    //   Constant: '<S67>/Constant1'
    //   Constant: '<S67>/Constant2'
    //   Constant: '<S67>/Constant3'
    //   DiscreteFilter: '<S62>/Discrete Filter'
    //   Gain: '<S62>/Gain'
    //   Gain: '<S97>/Gain'
    //   Gain: '<S97>/Gain1'
    //   MATLAB Function: '<S67>/Sync_Current_Calc'
    //   Sum: '<S97>/Sum'
    //   Sum: '<S97>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.drive_ref[2] -
      SwerveControl_B.xhat_b[0]) * SwerveControl_P.Gain_Gain_i -
      SwerveControl_B.xhat_b[1]) * SwerveControl_P.Gain1_Gain_g +
      SwerveControl_P.Gain_Gain_c5 * SwerveControl_B.DiscreteFilter[2]) + std::
      fmin(std::fmax((SwerveControl_B.x[2] - SwerveControl_B.c) * static_cast<
                     float>(-SwerveControl_P.Constant2_Value) / static_cast<
                     float>(SwerveControl_P.Constant1_Value[2]), static_cast<
                     float>(-SwerveControl_P.Constant3_Value)), static_cast<
           float>(SwerveControl_P.Constant3_Value));

    // Saturate: '<S99>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat_n) {
      // Saturate: '<S99>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_UpperSat_n;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat_m)
    {
      // Saturate: '<S99>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_LowerSat_m;
    } else {
      // Saturate: '<S99>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S99>/Saturation'

    // Sum: '<S102>/Sum' incorporates:
    //   Constant: '<S67>/Constant1'
    //   Constant: '<S67>/Constant2'
    //   Constant: '<S67>/Constant3'
    //   DiscreteFilter: '<S62>/Discrete Filter'
    //   Gain: '<S108>/Gain'
    //   Gain: '<S108>/Gain1'
    //   Gain: '<S62>/Gain'
    //   MATLAB Function: '<S67>/Sync_Current_Calc'
    //   Sum: '<S108>/Sum'
    //   Sum: '<S108>/Sum1'

    SwerveControl_B.fastest = (((SwerveControl_B.drive_ref[3] -
      SwerveControl_B.xhat_l[0]) * SwerveControl_P.Gain_Gain_n -
      SwerveControl_B.xhat_l[1]) * SwerveControl_P.Gain1_Gain_e +
      SwerveControl_P.Gain_Gain_c5 * SwerveControl_B.DiscreteFilter[3]) + std::
      fmin(std::fmax((SwerveControl_B.x[3] - SwerveControl_B.c) * static_cast<
                     float>(-SwerveControl_P.Constant2_Value) / static_cast<
                     float>(SwerveControl_P.Constant1_Value[3]), static_cast<
                     float>(-SwerveControl_P.Constant3_Value)), static_cast<
           float>(SwerveControl_P.Constant3_Value));

    // Saturate: '<S110>/Saturation'
    if (SwerveControl_B.fastest > SwerveControl_P.Saturation_UpperSat_o) {
      // Saturate: '<S110>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_UpperSat_o;
    } else if (SwerveControl_B.fastest < SwerveControl_P.Saturation_LowerSat_ny)
    {
      // Saturate: '<S110>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_LowerSat_ny;
    } else {
      // Saturate: '<S110>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_B.fastest;
    }

    // End of Saturate: '<S110>/Saturation'
    // Sum: '<S76>/Add1' incorporates:
    //   Gain: '<S76>/Gain2'
    //   UnitDelay: '<S76>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain_h[0] *
      SwerveControl_DW.UnitDelay_DSTATE[0] + SwerveControl_DW.UnitDelay_DSTATE[1]
      * SwerveControl_P.Gain2_Gain_h[2];
    SwerveControl_B.c = SwerveControl_DW.UnitDelay_DSTATE[0] *
      SwerveControl_P.Gain2_Gain_h[1] + SwerveControl_DW.UnitDelay_DSTATE[1] *
      SwerveControl_P.Gain2_Gain_h[3];

    // Update for UnitDelay: '<S76>/Unit Delay' incorporates:
    //   Delay: '<S69>/Delay'
    //   Gain: '<S76>/Gain2'
    //   Gain: '<S76>/Gain3'
    //   Gain: '<S76>/Gain4'
    //   Sum: '<S76>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[0] = (SwerveControl_P.Gain3_Gain_i[0] *
      SwerveControl_DW.Delay_DSTATE_b[0U] + SwerveControl_P.Gain4_Gain_d[0] *
      rtb_Subtract) + SwerveControl_B.fastest;

    // Sum: '<S87>/Add1' incorporates:
    //   Gain: '<S87>/Gain2'
    //   UnitDelay: '<S87>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain_g[0] *
      SwerveControl_DW.UnitDelay_DSTATE_p[0] +
      SwerveControl_DW.UnitDelay_DSTATE_p[1] * SwerveControl_P.Gain2_Gain_g[2];

    // Update for UnitDelay: '<S76>/Unit Delay' incorporates:
    //   Delay: '<S69>/Delay'
    //   Gain: '<S76>/Gain2'
    //   Gain: '<S76>/Gain3'
    //   Gain: '<S76>/Gain4'
    //   Sum: '<S76>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[1] = (SwerveControl_DW.Delay_DSTATE_b[0U] *
      SwerveControl_P.Gain3_Gain_i[1] + SwerveControl_P.Gain4_Gain_d[1] *
      rtb_Subtract) + SwerveControl_B.c;

    // Sum: '<S87>/Add1' incorporates:
    //   Gain: '<S87>/Gain2'
    //   UnitDelay: '<S87>/Unit Delay'

    SwerveControl_B.c = SwerveControl_DW.UnitDelay_DSTATE_p[0] *
      SwerveControl_P.Gain2_Gain_g[1] + SwerveControl_DW.UnitDelay_DSTATE_p[1] *
      SwerveControl_P.Gain2_Gain_g[3];

    // Update for UnitDelay: '<S87>/Unit Delay' incorporates:
    //   Delay: '<S80>/Delay'
    //   Gain: '<S87>/Gain2'
    //   Gain: '<S87>/Gain3'
    //   Gain: '<S87>/Gain4'
    //   Sum: '<S87>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[0] = (SwerveControl_P.Gain3_Gain_p[0] *
      SwerveControl_DW.Delay_DSTATE_g[0U] + SwerveControl_P.Gain4_Gain_c[0] *
      rtb_Subtract_jp) + SwerveControl_B.fastest;

    // Sum: '<S98>/Add1' incorporates:
    //   Gain: '<S98>/Gain2'
    //   UnitDelay: '<S98>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain_b[0] *
      SwerveControl_DW.UnitDelay_DSTATE_m[0] +
      SwerveControl_DW.UnitDelay_DSTATE_m[1] * SwerveControl_P.Gain2_Gain_b[2];

    // Update for UnitDelay: '<S87>/Unit Delay' incorporates:
    //   Delay: '<S80>/Delay'
    //   Gain: '<S87>/Gain2'
    //   Gain: '<S87>/Gain3'
    //   Gain: '<S87>/Gain4'
    //   Sum: '<S87>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[1] = (SwerveControl_DW.Delay_DSTATE_g[0U]
      * SwerveControl_P.Gain3_Gain_p[1] + SwerveControl_P.Gain4_Gain_c[1] *
      rtb_Subtract_jp) + SwerveControl_B.c;

    // Sum: '<S98>/Add1' incorporates:
    //   Gain: '<S98>/Gain2'
    //   UnitDelay: '<S98>/Unit Delay'

    SwerveControl_B.c = SwerveControl_DW.UnitDelay_DSTATE_m[0] *
      SwerveControl_P.Gain2_Gain_b[1] + SwerveControl_DW.UnitDelay_DSTATE_m[1] *
      SwerveControl_P.Gain2_Gain_b[3];

    // Update for UnitDelay: '<S98>/Unit Delay' incorporates:
    //   Delay: '<S91>/Delay'
    //   Gain: '<S98>/Gain2'
    //   Gain: '<S98>/Gain3'
    //   Gain: '<S98>/Gain4'
    //   Sum: '<S98>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[0] = (SwerveControl_P.Gain3_Gain_o[0] *
      SwerveControl_DW.Delay_DSTATE_l[0U] + SwerveControl_P.Gain4_Gain_g[0] *
      rtb_Subtract_g) + SwerveControl_B.fastest;

    // Sum: '<S109>/Add1' incorporates:
    //   Gain: '<S109>/Gain2'
    //   UnitDelay: '<S109>/Unit Delay'

    SwerveControl_B.fastest = SwerveControl_P.Gain2_Gain[0] *
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] * SwerveControl_P.Gain2_Gain[2];

    // Update for UnitDelay: '<S98>/Unit Delay' incorporates:
    //   Delay: '<S91>/Delay'
    //   Gain: '<S98>/Gain2'
    //   Gain: '<S98>/Gain3'
    //   Gain: '<S98>/Gain4'
    //   Sum: '<S98>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[1] = (SwerveControl_DW.Delay_DSTATE_l[0U]
      * SwerveControl_P.Gain3_Gain_o[1] + SwerveControl_P.Gain4_Gain_g[1] *
      rtb_Subtract_g) + SwerveControl_B.c;

    // Sum: '<S109>/Add1' incorporates:
    //   Gain: '<S109>/Gain2'
    //   UnitDelay: '<S109>/Unit Delay'

    SwerveControl_B.c = SwerveControl_DW.UnitDelay_DSTATE_mk[0] *
      SwerveControl_P.Gain2_Gain[1] + SwerveControl_DW.UnitDelay_DSTATE_mk[1] *
      SwerveControl_P.Gain2_Gain[3];

    // Update for UnitDelay: '<S109>/Unit Delay' incorporates:
    //   Delay: '<S102>/Delay'
    //   Gain: '<S109>/Gain2'
    //   Gain: '<S109>/Gain3'
    //   Gain: '<S109>/Gain4'
    //   Sum: '<S109>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_mk[0] = (SwerveControl_P.Gain3_Gain[0] *
      SwerveControl_DW.Delay_DSTATE[0U] + SwerveControl_P.Gain4_Gain[0] *
      rtb_Subtract_a) + SwerveControl_B.fastest;
    SwerveControl_DW.UnitDelay_DSTATE_mk[1] = (SwerveControl_DW.Delay_DSTATE[0U]
      * SwerveControl_P.Gain3_Gain[1] + SwerveControl_P.Gain4_Gain[1] *
      rtb_Subtract_a) + SwerveControl_B.c;

    // Update for UnitDelay: '<S1>/Ready_z1'
    SwerveControl_DW.Ready_z1_DSTATE = SwerveControl_B.ready;

    // Update for UnitDelay: '<S1>/PlannedTwist_z1'
    SwerveControl_DW.PlannedTwist_z1_DSTATE[0] = twist_planned_idx_0;
    SwerveControl_DW.PlannedTwist_z1_DSTATE[1] = twist_planned_idx_1;
    SwerveControl_DW.PlannedTwist_z1_DSTATE[2] = twist_planned_idx_2;

    // Update for UnitDelay: '<S68>/UD' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[0] = SwerveControl_B.y[0];

    // Update for DiscreteFilter: '<S62>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[0] = twist_body_idx_2;

    // Update for UnitDelay: '<S68>/UD' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[1] = SwerveControl_B.y[1];

    // Update for DiscreteFilter: '<S62>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[1] = twist_body_idx_0;

    // Update for UnitDelay: '<S68>/UD' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[2] = SwerveControl_B.y[2];

    // Update for DiscreteFilter: '<S62>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[2] = twist_body_idx_1;

    // Update for UnitDelay: '<S68>/UD' incorporates:
    //   SampleTimeMath: '<S68>/TSamp'
    //
    //  About '<S68>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S68>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[3] = SwerveControl_B.angle;

    // Update for DiscreteFilter: '<S62>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[3] = rtb_Sum;

    // Update for Delay: '<S102>/Delay'
    SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_DW.Delay_DSTATE[1];
    SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_B.Saturation_f;

    // Update for Delay: '<S91>/Delay'
    SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_DW.Delay_DSTATE_l[1];
    SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_B.Saturation_e;

    // Update for Delay: '<S80>/Delay'
    SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_DW.Delay_DSTATE_g[1];
    SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_B.Saturation_p;

    // Update for Delay: '<S69>/Delay'
    SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_DW.Delay_DSTATE_b[1];
    SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_B.Saturation;
    srUpdateBC(SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC);
  } else if (SwerveControl_DW.Chassis_Control_Enabled_MODE) {
    // Disable for Saturate: '<S77>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S88>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S99>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S110>/Saturation' incorporates:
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
  (&SwerveControl_M)->Sizes.checksums[0] = (2865098495U);
  (&SwerveControl_M)->Sizes.checksums[1] = (3706418574U);
  (&SwerveControl_M)->Sizes.checksums[2] = (3882250368U);
  (&SwerveControl_M)->Sizes.checksums[3] = (3723715331U);

  {
    static const sysRanDType rtAlwaysEnabled{ SUBSYS_RAN_BC_ENABLE };

    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[9];
    (&SwerveControl_M)->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[2] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[3] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[4] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[5] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[6] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[7] = (sysRanDType *)
      &SwerveControl_DW.Chassis_Control_Enabled_SubsysRanBC;
    systemRan[8] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr((&SwerveControl_M)->extModeInfo,
      &(&SwerveControl_M)->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr((&SwerveControl_M)->extModeInfo, (&SwerveControl_M)
                        ->Sizes.checksums);
    rteiSetTPtr((&SwerveControl_M)->extModeInfo, rtmGetTPtr((&SwerveControl_M)));
  }

  // InitializeConditions for UnitDelay: '<S76>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[0] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S87>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[0] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S98>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[0] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S109>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S76>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[1] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S87>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[1] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S98>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[1] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S109>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S1>/Ready_z1'
  SwerveControl_DW.Ready_z1_DSTATE = SwerveControl_P.Ready_z1_InitialCondition;

  // InitializeConditions for UnitDelay: '<S1>/PlannedTwist_z1'
  SwerveControl_DW.PlannedTwist_z1_DSTATE[0] =
    SwerveControl_P.PlannedTwist_z1_InitialCondition;
  SwerveControl_DW.PlannedTwist_z1_DSTATE[1] =
    SwerveControl_P.PlannedTwist_z1_InitialCondition;
  SwerveControl_DW.PlannedTwist_z1_DSTATE[2] =
    SwerveControl_P.PlannedTwist_z1_InitialCondition;

  // InitializeConditions for UnitDelay: '<S68>/UD'
  //
  //  Block description for '<S68>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[0] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

  // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[0] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S68>/UD'
  //
  //  Block description for '<S68>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[1] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

  // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[1] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S68>/UD'
  //
  //  Block description for '<S68>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[2] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

  // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[2] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S68>/UD'
  //
  //  Block description for '<S68>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[3] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaledInput;

  // InitializeConditions for DiscreteFilter: '<S62>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[3] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // SystemInitialize for MATLAB Function: '<S5>/Frame_StateMachine'
  SwerveControl_DW.startup_wait = true;

  // InitializeConditions for Delay: '<S102>/Delay'
  SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S91>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S80>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S69>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_P.Delay_InitialCondition_d;

  // InitializeConditions for Delay: '<S102>/Delay'
  SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S91>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S80>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S69>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_P.Delay_InitialCondition_d;

  // SystemInitialize for Saturate: '<S77>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S88>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S99>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S110>/Saturation' incorporates:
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
