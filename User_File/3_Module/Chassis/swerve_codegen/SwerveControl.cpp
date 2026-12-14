//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.cpp
//
// Code generated for Simulink model 'SwerveControl'.
//
// Model version                  : 1.20
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Fri Dec  4 21:20:06 2026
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
#include <stdint.h>
#include <stdbool.h>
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
  float old_position_idx_0;
  float old_position_idx_1;
  float old_position_idx_2;
  float old_position_idx_3;
  float rtb_Subtract;
  float rtb_Subtract_a;
  float rtb_Subtract_g;
  float rtb_Subtract_jp;
  int32_t b_k;
  int32_t k;
  int32_t qY_0;
  uint32_t qY;
  bool tied;
  static const float d_y[4]{ 0.34F, -0.34F, -0.34F, 0.34F };

  static const float c_x[4]{ 0.34F, 0.34F, -0.34F, -0.34F };

  bool exitg1;

  // Reset subsysRan breadcrumbs
  srClearBC(SwerveControl_DW.Subsystem_SubsysRanBC);

  // Outputs for Enabled SubSystem: '<Root>/Subsystem' incorporates:
  //   EnablePort: '<S1>/Chassis_Input_Bus1'

  // Inport generated from: '<Root>/In Bus Element3'
  if (SwerveControl_U.Chassis_Input_Bus_enable) {
    if (static_cast<bool>(static_cast<int32_t>(SwerveControl_DW.Subsystem_MODE) ^
                          1)) {
      // InitializeConditions for UnitDelay: '<S18>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[0] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S29>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[0] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S40>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[0] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S51>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S18>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE[1] =
        SwerveControl_P.UnitDelay_InitialCondition;

      // InitializeConditions for UnitDelay: '<S29>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_p[1] =
        SwerveControl_P.UnitDelay_InitialCondition_o;

      // InitializeConditions for UnitDelay: '<S40>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_m[1] =
        SwerveControl_P.UnitDelay_InitialCondition_e;

      // InitializeConditions for UnitDelay: '<S51>/Unit Delay'
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
        SwerveControl_P.UnitDelay_InitialCondition_l;

      // InitializeConditions for UnitDelay: '<S6>/UD'
      //
      //  Block description for '<S6>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[0] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[0] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S6>/UD'
      //
      //  Block description for '<S6>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[1] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[1] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S6>/UD'
      //
      //  Block description for '<S6>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[2] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[2] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for UnitDelay: '<S6>/UD'
      //
      //  Block description for '<S6>/UD':
      //
      //   Store in Global RAM

      SwerveControl_DW.UD_DSTATE[3] =
        SwerveControl_P.DiscreteDerivative_ICPrevScaled;

      // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
      SwerveControl_DW.DiscreteFilter_states[3] =
        SwerveControl_P.DiscreteFilter_InitialStates;

      // InitializeConditions for Delay: '<S44>/Delay'
      SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S33>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[0] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S22>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[0] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S11>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[0] =
        SwerveControl_P.Delay_InitialCondition_d;

      // InitializeConditions for Delay: '<S44>/Delay'
      SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

      // InitializeConditions for Delay: '<S33>/Delay'
      SwerveControl_DW.Delay_DSTATE_l[1] =
        SwerveControl_P.Delay_InitialCondition_m;

      // InitializeConditions for Delay: '<S22>/Delay'
      SwerveControl_DW.Delay_DSTATE_g[1] =
        SwerveControl_P.Delay_InitialCondition_j;

      // InitializeConditions for Delay: '<S11>/Delay'
      SwerveControl_DW.Delay_DSTATE_b[1] =
        SwerveControl_P.Delay_InitialCondition_d;

      // SystemReset for MATLAB Function: '<S1>/MATLAB Function1'
      SwerveControl_DW.yaw_latch_not_empty = false;
      SwerveControl_DW.settle_ticks = 0U;

      // SystemReset for MATLAB Function: '<S1>/Swerve Control'
      SwerveControl_DW.position_not_empty = false;
      SwerveControl_DW.Subsystem_MODE = true;
    }

    // Sum: '<S18>/Subtract' incorporates:
    //   Gain: '<S18>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S18>/Unit Delay'

    rtb_Subtract = SwerveControl_U.Chassis_Input_Bus_dji_vel[0] -
      (SwerveControl_P.Gain_Gain[0] * SwerveControl_DW.UnitDelay_DSTATE[0] +
       SwerveControl_P.Gain_Gain[1] * SwerveControl_DW.UnitDelay_DSTATE[1]);

    // Sum: '<S18>/Add' incorporates:
    //   Gain: '<S18>/Gain1'
    //   UnitDelay: '<S18>/Unit Delay'

    SwerveControl_B.xhat[0] = SwerveControl_P.Gain1_Gain[0] * rtb_Subtract +
      SwerveControl_DW.UnitDelay_DSTATE[0];
    SwerveControl_B.xhat[1] = SwerveControl_P.Gain1_Gain[1] * rtb_Subtract +
      SwerveControl_DW.UnitDelay_DSTATE[1];

    // Sum: '<S29>/Subtract' incorporates:
    //   Gain: '<S29>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S29>/Unit Delay'

    rtb_Subtract_jp = SwerveControl_U.Chassis_Input_Bus_dji_vel[1] -
      (SwerveControl_P.Gain_Gain_e[0] * SwerveControl_DW.UnitDelay_DSTATE_p[0] +
       SwerveControl_P.Gain_Gain_e[1] * SwerveControl_DW.UnitDelay_DSTATE_p[1]);

    // Sum: '<S29>/Add' incorporates:
    //   Gain: '<S29>/Gain1'
    //   UnitDelay: '<S29>/Unit Delay'

    SwerveControl_B.xhat_h[0] = SwerveControl_P.Gain1_Gain_a[0] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[0];
    SwerveControl_B.xhat_h[1] = SwerveControl_P.Gain1_Gain_a[1] *
      rtb_Subtract_jp + SwerveControl_DW.UnitDelay_DSTATE_p[1];

    // Sum: '<S40>/Subtract' incorporates:
    //   Gain: '<S40>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S40>/Unit Delay'

    rtb_Subtract_g = SwerveControl_U.Chassis_Input_Bus_dji_vel[2] -
      (SwerveControl_P.Gain_Gain_o[0] * SwerveControl_DW.UnitDelay_DSTATE_m[0] +
       SwerveControl_P.Gain_Gain_o[1] * SwerveControl_DW.UnitDelay_DSTATE_m[1]);

    // Sum: '<S40>/Add' incorporates:
    //   Gain: '<S40>/Gain1'
    //   UnitDelay: '<S40>/Unit Delay'

    SwerveControl_B.xhat_b[0] = SwerveControl_P.Gain1_Gain_k[0] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[0];
    SwerveControl_B.xhat_b[1] = SwerveControl_P.Gain1_Gain_k[1] * rtb_Subtract_g
      + SwerveControl_DW.UnitDelay_DSTATE_m[1];

    // Sum: '<S51>/Subtract' incorporates:
    //   Gain: '<S51>/Gain'
    //   Inport generated from: '<Root>/In Bus Element2'
    //   UnitDelay: '<S51>/Unit Delay'

    rtb_Subtract_a = SwerveControl_U.Chassis_Input_Bus_dji_vel[3] -
      (SwerveControl_P.Gain_Gain_c[0] * SwerveControl_DW.UnitDelay_DSTATE_mk[0]
       + SwerveControl_P.Gain_Gain_c[1] * SwerveControl_DW.UnitDelay_DSTATE_mk[1]);

    // Sum: '<S51>/Add' incorporates:
    //   Gain: '<S51>/Gain1'
    //   UnitDelay: '<S51>/Unit Delay'

    mode = SwerveControl_P.Gain1_Gain_aw[0] * rtb_Subtract_a +
      SwerveControl_DW.UnitDelay_DSTATE_mk[0];
    SwerveControl_B.xhat_l[0] = mode;

    // SignalConversion generated from: '<S1>/Mux1'
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[0] = SwerveControl_B.xhat[0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[2] = SwerveControl_B.xhat_h
      [0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[4] = SwerveControl_B.xhat_b
      [0];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[6] = mode;

    // Sum: '<S51>/Add' incorporates:
    //   Gain: '<S51>/Gain1'
    //   UnitDelay: '<S51>/Unit Delay'

    mode = SwerveControl_P.Gain1_Gain_aw[1] * rtb_Subtract_a +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1];
    SwerveControl_B.xhat_l[1] = mode;

    // SignalConversion generated from: '<S1>/Mux1'
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[1] = SwerveControl_B.xhat[1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[3] = SwerveControl_B.xhat_h
      [1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[5] = SwerveControl_B.xhat_b
      [1];
    SwerveControl_B.TmpSignalConversionAtTAQSigLogg[7] = mode;

    // MATLAB Function: '<S1>/MATLAB Function1' incorporates:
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
          qY_0 = static_cast<int32_t>(SwerveControl_DW.settle_ticks -
            /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/
            /*MW:OvSatOk*/ 1U);
          if (static_cast<int32_t>(SwerveControl_DW.settle_ticks - 1U) >
              SwerveControl_DW.settle_ticks) {
            qY_0 = 0;
          }

          SwerveControl_DW.settle_ticks = static_cast<uint16_t>(qY_0);
        }
      } else {
        qY_0 = static_cast<int32_t>(SwerveControl_DW.settle_ticks - 1U);
        if (static_cast<int32_t>(SwerveControl_DW.settle_ticks - 1U) >
            SwerveControl_DW.settle_ticks) {
          qY_0 = 0;
        }

        SwerveControl_DW.settle_ticks = static_cast<uint16_t>(qY_0);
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

    // MultiPortSwitch: '<S1>/Multiport Switch' incorporates:
    //   Constant: '<S1>/Constant'
    //   Inport generated from: '<Root>/In Bus Element'

    switch (static_cast<int32_t>(mode)) {
     case 1:
      mode = SwerveControl_U.Chassis_Input_Bus_twist[2];
      break;

     case 2:
      mode = SwerveControl_P.Constant_Value;
      break;

     default:
      // DeadZone: '<S1>/Dead Zone' incorporates:
      //   MATLAB Function: '<S1>/MATLAB Function1'

      if (SwerveControl_B.speed > SwerveControl_P.DeadZone_End) {
        SwerveControl_B.error = SwerveControl_B.speed -
          SwerveControl_P.DeadZone_End;
      } else if (SwerveControl_B.speed >= SwerveControl_P.DeadZone_Start) {
        SwerveControl_B.error = 0.0F;
      } else {
        SwerveControl_B.error = SwerveControl_B.speed -
          SwerveControl_P.DeadZone_Start;
      }

      // Gain: '<S94>/Proportional Gain' incorporates:
      //   DeadZone: '<S1>/Dead Zone'

      mode = SwerveControl_P.PIDController_P * SwerveControl_B.error;

      // Saturate: '<S96>/Saturation'
      if (mode > SwerveControl_P.PIDController_UpperSaturationLi) {
        mode = SwerveControl_P.PIDController_UpperSaturationLi;
      } else if (mode < SwerveControl_P.PIDController_LowerSaturationLi) {
        mode = SwerveControl_P.PIDController_LowerSaturationLi;
      }

      // End of Saturate: '<S96>/Saturation'
      break;
    }

    // End of MultiPortSwitch: '<S1>/Multiport Switch'

    // MATLAB Function: '<S1>/Swerve Control' incorporates:
    //   Assignment: '<S1>/Assignment'
    //   Constant: '<S1>/Steering Offset'
    //   Inport generated from: '<Root>/In Bus Element1'
    //   Inport generated from: '<Root>/In Bus Element'
    //   SignalConversion generated from: '<S1>/Assignment'

    if (static_cast<bool>(static_cast<int32_t>
                          (SwerveControl_DW.position_not_empty) ^ 1)) {
      SwerveControl_DW.position_not_empty = true;
      SwerveControl_DW.homed = false;
      SwerveControl_DW.dwell = 0U;
      SwerveControl_DW.position[0] = SwerveControl_U.Chassis_Input_Bus_dm_pos[0];
      SwerveControl_DW.target[0] = 0.0F;
      SwerveControl_DW.holding[0] = true;
      SwerveControl_DW.drive[0] = 0.0F;
      SwerveControl_B.steer_ff[0] = 0.0F;
      SwerveControl_DW.position[1] = SwerveControl_U.Chassis_Input_Bus_dm_pos[1];
      SwerveControl_DW.target[1] = 0.0F;
      SwerveControl_DW.holding[1] = true;
      SwerveControl_DW.drive[1] = 0.0F;
      SwerveControl_B.steer_ff[1] = 0.0F;
      SwerveControl_DW.position[2] = SwerveControl_U.Chassis_Input_Bus_dm_pos[2];
      SwerveControl_DW.target[2] = 0.0F;
      SwerveControl_DW.holding[2] = true;
      SwerveControl_DW.drive[2] = 0.0F;
      SwerveControl_B.steer_ff[2] = 0.0F;
      SwerveControl_DW.position[3] = SwerveControl_U.Chassis_Input_Bus_dm_pos[3];
      SwerveControl_DW.target[3] = 0.0F;
      SwerveControl_DW.holding[3] = true;
      SwerveControl_DW.drive[3] = 0.0F;
      SwerveControl_B.steer_ff[3] = 0.0F;
      SwerveControl_B.ready = false;
    } else {
      old_position_idx_0 = SwerveControl_DW.position[0];
      SwerveControl_B.theta_actual[0] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[0] -
          SwerveControl_P.SteeringOffset_Value[0]);
      old_position_idx_1 = SwerveControl_DW.position[1];
      SwerveControl_B.theta_actual[1] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[1] -
          SwerveControl_P.SteeringOffset_Value[1]);
      old_position_idx_2 = SwerveControl_DW.position[2];
      SwerveControl_B.theta_actual[2] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[2] -
          SwerveControl_P.SteeringOffset_Value[2]);
      old_position_idx_3 = SwerveControl_DW.position[3];
      SwerveControl_B.theta_actual[3] =
        -(SwerveControl_U.Chassis_Input_Bus_dm_pos[3] -
          SwerveControl_P.SteeringOffset_Value[3]);
      if (static_cast<bool>(static_cast<int32_t>(SwerveControl_DW.homed) ^ 1)) {
        mode = SwerveControl_P.SteeringOffset_Value[0] -
          SwerveControl_DW.position[0];
        if (std::abs(mode) <= 0.002F) {
          SwerveControl_DW.position[0] = SwerveControl_P.SteeringOffset_Value[0];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.error = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.error = -1.0F;
          } else {
            SwerveControl_B.error = (mode > 0.0F);
          }

          SwerveControl_DW.position[0] += SwerveControl_B.error * 0.002F;
        }

        mode = SwerveControl_P.SteeringOffset_Value[1] -
          SwerveControl_DW.position[1];
        if (std::abs(mode) <= 0.002F) {
          SwerveControl_DW.position[1] = SwerveControl_P.SteeringOffset_Value[1];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.error = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.error = -1.0F;
          } else {
            SwerveControl_B.error = (mode > 0.0F);
          }

          SwerveControl_DW.position[1] += SwerveControl_B.error * 0.002F;
        }

        mode = SwerveControl_P.SteeringOffset_Value[2] -
          SwerveControl_DW.position[2];
        if (std::abs(mode) <= 0.002F) {
          SwerveControl_DW.position[2] = SwerveControl_P.SteeringOffset_Value[2];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.error = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.error = -1.0F;
          } else {
            SwerveControl_B.error = (mode > 0.0F);
          }

          SwerveControl_DW.position[2] += SwerveControl_B.error * 0.002F;
        }

        mode = SwerveControl_P.SteeringOffset_Value[3] -
          SwerveControl_DW.position[3];
        if (std::abs(mode) <= 0.002F) {
          SwerveControl_DW.position[3] = SwerveControl_P.SteeringOffset_Value[3];
        } else {
          if (std::isnan(mode)) {
            SwerveControl_B.error = (rtNaNF);
          } else if (mode < 0.0F) {
            SwerveControl_B.error = -1.0F;
          } else {
            SwerveControl_B.error = (mode > 0.0F);
          }

          SwerveControl_DW.position[3] += SwerveControl_B.error * 0.002F;
        }

        tied = true;
        qY_0 = 0;
        exitg1 = false;
        while ((!exitg1) && (qY_0 < 4)) {
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.position[qY_0] ==
                                 SwerveControl_P.SteeringOffset_Value[qY_0]) ^ 1))
          {
            tied = false;
            exitg1 = true;
          } else {
            qY_0++;
          }
        }

        if (tied) {
          SwerveControl_B.TSamp[0] = std::abs(SwerveControl_B.theta_actual[0]);
          SwerveControl_B.TSamp[1] = std::abs(SwerveControl_B.theta_actual[1]);
          SwerveControl_B.TSamp[2] = std::abs(SwerveControl_B.theta_actual[2]);
          SwerveControl_B.TSamp[3] = std::abs(SwerveControl_B.theta_actual[3]);
          qY_0 = 0;
          exitg1 = false;
          while ((!exitg1) && (qY_0 < 4)) {
            if (static_cast<bool>(static_cast<int32_t>
                                  (SwerveControl_B.TSamp[qY_0] <= 0.05F) ^ 1)) {
              tied = false;
              exitg1 = true;
            } else {
              qY_0++;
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

        SwerveControl_DW.homed = (SwerveControl_DW.dwell >= 50U);
        SwerveControl_DW.drive[0] = 0.0F;
        SwerveControl_DW.drive[1] = 0.0F;
        SwerveControl_DW.drive[2] = 0.0F;
        SwerveControl_DW.drive[3] = 0.0F;
      } else {
        for (qY_0 = 0; qY_0 < 4; qY_0++) {
          SwerveControl_B.vx = SwerveControl_U.Chassis_Input_Bus_twist[0] - mode
            * d_y[qY_0];
          SwerveControl_B.vy = mode * c_x[qY_0] +
            SwerveControl_U.Chassis_Input_Bus_twist[1];
          SwerveControl_B.speed = rt_hypotf_snf(SwerveControl_B.vx,
            SwerveControl_B.vy);
          if (SwerveControl_B.speed <= 0.01F) {
            SwerveControl_DW.holding[qY_0] = true;
          } else if (SwerveControl_B.speed >= 0.02F) {
            SwerveControl_DW.holding[qY_0] = false;
          }

          SwerveControl_B.error = 0.0F;
          if (static_cast<bool>(static_cast<int32_t>
                                (SwerveControl_DW.holding[qY_0]) ^ 1)) {
            SwerveControl_B.error = rt_atan2f_snf(SwerveControl_B.vy,
              SwerveControl_B.vx);
            SwerveControl_B.vx = SwerveControl_DW.target[qY_0];
            SwerveControl_B.vy = 0.0F;
            SwerveControl_B.continuing_k = 0;
            SwerveControl_B.continuity_cost = (rtInfF);
            for (k = 0; k < 9; k++) {
              SwerveControl_B.candidate = (static_cast<float>(k) - 4.0F) *
                3.14159274F + SwerveControl_B.error;
              SwerveControl_B.distance = std::abs(SwerveControl_B.candidate -
                SwerveControl_B.vx);
              if ((SwerveControl_B.distance < SwerveControl_B.continuity_cost -
                   1.0E-6F) || ((std::abs(SwerveControl_B.distance -
                     SwerveControl_B.continuity_cost) <= 1.0E-6F) && (std::abs
                    (SwerveControl_B.candidate) < std::abs(SwerveControl_B.vy))))
              {
                SwerveControl_B.vy = SwerveControl_B.candidate;
                SwerveControl_B.continuing_k = k - 4;
                SwerveControl_B.continuity_cost = SwerveControl_B.distance;
              }
            }

            SwerveControl_B.continuity_cost = 0.0F;
            k = 0;
            SwerveControl_B.distance = (rtInfF);
            SwerveControl_B.best_continuity = (rtInfF);
            for (b_k = 0; b_k < 9; b_k++) {
              SwerveControl_B.candidate = (static_cast<float>(b_k) - 4.0F) *
                3.14159274F + SwerveControl_B.error;
              if (static_cast<bool>(static_cast<bool>(static_cast<int32_t>
                    (SwerveControl_B.candidate < -6.28318548F) ^ 1) &
                                    static_cast<bool>(static_cast<int32_t>
                    (SwerveControl_B.candidate > 6.28318548F) ^ 1))) {
                SwerveControl_B.cost = std::abs(SwerveControl_B.candidate -
                  SwerveControl_B.theta_actual[qY_0]);
                SwerveControl_B.continuity = std::abs(SwerveControl_B.candidate
                  - SwerveControl_B.vx);
                tied = (std::abs(SwerveControl_B.cost - SwerveControl_B.distance)
                        <= 1.0E-6F);
                if ((static_cast<bool>((SwerveControl_B.continuity <
                                        SwerveControl_B.best_continuity -
                                        1.0E-6F) & tied) | (SwerveControl_B.cost
                      < SwerveControl_B.distance - 1.0E-6F)) || (tied && (std::
                      abs(SwerveControl_B.continuity -
                          SwerveControl_B.best_continuity) <= 1.0E-6F) && (std::
                      abs(SwerveControl_B.candidate) < std::abs
                      (SwerveControl_B.continuity_cost)))) {
                  SwerveControl_B.continuity_cost = SwerveControl_B.candidate;
                  k = b_k - 4;
                  SwerveControl_B.distance = SwerveControl_B.cost;
                  SwerveControl_B.best_continuity = SwerveControl_B.continuity;
                }
              }
            }

            if ((std::abs(SwerveControl_B.vy) <= 6.28318548F) && (std::abs
                 (SwerveControl_B.vy - SwerveControl_B.theta_actual[qY_0]) -
                 SwerveControl_B.distance < 0.0872664601F)) {
              SwerveControl_B.continuity_cost = SwerveControl_B.vy;
              k = SwerveControl_B.continuing_k;
            }

            SwerveControl_B.continuing_k = 1;
            if (k - ((k >> 1) << 1) != 0) {
              SwerveControl_B.continuing_k = -1;
            }

            SwerveControl_DW.target[qY_0] = SwerveControl_B.continuity_cost;
            SwerveControl_B.error = std::abs(SwerveControl_B.continuity_cost -
              SwerveControl_B.theta_actual[qY_0]);
            if (SwerveControl_B.error <= 0.0872664601F) {
              SwerveControl_B.error = 1.0F;
            } else if (SwerveControl_B.error >= 1.57079637F) {
              SwerveControl_B.error = 0.0F;
            } else {
              SwerveControl_B.error = std::cos((SwerveControl_B.error -
                0.0872664601F) / 1.48352993F * 1.57079637F);
            }

            SwerveControl_B.error = std::fmin(std::fmax(SwerveControl_B.speed *
              static_cast<float>(SwerveControl_B.continuing_k) *
              SwerveControl_B.error * 19.2032089F / 0.05F, -800.0F), 800.0F);
          }

          SwerveControl_B.speed = std::abs(SwerveControl_DW.drive[qY_0]);
          SwerveControl_B.vx = std::abs(SwerveControl_B.error);
          SwerveControl_B.continuity_cost = SwerveControl_DW.drive[qY_0];
          if (SwerveControl_B.continuity_cost * SwerveControl_B.error < 0.0F) {
            SwerveControl_B.vy = SwerveControl_B.speed / 1000.0F;
            if (SwerveControl_B.vy >= 0.001F) {
              if (std::isnan(SwerveControl_B.continuity_cost)) {
                SwerveControl_B.error = (rtNaNF);
              } else if (SwerveControl_B.continuity_cost < 0.0F) {
                SwerveControl_B.error = -1.0F;
              } else {
                SwerveControl_B.error = (SwerveControl_B.continuity_cost > 0.0F);
              }

              SwerveControl_DW.drive[qY_0] = std::fmax(0.0F,
                SwerveControl_B.speed - 1.0F) * SwerveControl_B.error;
            } else {
              if (SwerveControl_B.error < 0.0F) {
                SwerveControl_B.continuing_k = -1;
              } else {
                SwerveControl_B.continuing_k = (SwerveControl_B.error > 0.0F);
              }

              SwerveControl_DW.drive[qY_0] = std::fmin(SwerveControl_B.vx,
                (0.001F - SwerveControl_B.vy) * 500.0F) * static_cast<float>
                (SwerveControl_B.continuing_k);
            }
          } else if (SwerveControl_B.vx > SwerveControl_B.speed) {
            if (SwerveControl_B.error < 0.0F) {
              SwerveControl_B.continuing_k = -1;
            } else {
              SwerveControl_B.continuing_k = (SwerveControl_B.error > 0.0F);
            }

            SwerveControl_DW.drive[qY_0] = std::fmin(SwerveControl_B.vx,
              SwerveControl_B.speed + 0.5F) * static_cast<float>
              (SwerveControl_B.continuing_k);
          } else {
            if (std::isnan(SwerveControl_B.continuity_cost)) {
              SwerveControl_B.error = (rtNaNF);
            } else if (SwerveControl_B.continuity_cost < 0.0F) {
              SwerveControl_B.error = -1.0F;
            } else {
              SwerveControl_B.error = (SwerveControl_B.continuity_cost > 0.0F);
            }

            SwerveControl_DW.drive[qY_0] = std::fmax(SwerveControl_B.vx,
              SwerveControl_B.speed - 1.0F) * SwerveControl_B.error;
          }

          SwerveControl_B.speed = SwerveControl_P.SteeringOffset_Value[qY_0] -
            SwerveControl_DW.target[qY_0];
          SwerveControl_B.vy = SwerveControl_DW.position[qY_0];
          SwerveControl_B.error = SwerveControl_B.speed - SwerveControl_B.vy;
          if (std::abs(SwerveControl_B.error) <= 0.0100000007F) {
            SwerveControl_DW.position[qY_0] = SwerveControl_B.speed;
          } else {
            if (std::isnan(SwerveControl_B.error)) {
              SwerveControl_B.error = (rtNaNF);
            } else if (SwerveControl_B.error < 0.0F) {
              SwerveControl_B.error = -1.0F;
            } else {
              SwerveControl_B.error = (SwerveControl_B.error > 0.0F);
            }

            SwerveControl_DW.position[qY_0] = SwerveControl_B.error *
              0.0100000007F + SwerveControl_B.vy;
          }
        }
      }

      SwerveControl_B.steer_ff[0] = (SwerveControl_DW.position[0] -
        old_position_idx_0) * 0.4F / 0.001F;
      SwerveControl_B.steer_ff[1] = (SwerveControl_DW.position[1] -
        old_position_idx_1) * 0.4F / 0.001F;
      SwerveControl_B.steer_ff[2] = (SwerveControl_DW.position[2] -
        old_position_idx_2) * 0.4F / 0.001F;
      SwerveControl_B.steer_ff[3] = (SwerveControl_DW.position[3] -
        old_position_idx_3) * 0.4F / 0.001F;
      SwerveControl_B.ready = SwerveControl_DW.homed;
    }

    SwerveControl_B.raw_command[0] = SwerveControl_DW.position[0];
    SwerveControl_B.raw_command[1] = SwerveControl_DW.position[1];
    SwerveControl_B.raw_command[2] = SwerveControl_DW.position[2];
    SwerveControl_B.raw_command[3] = SwerveControl_DW.position[3];

    // MATLAB Function: '<S1>/MATLAB Function' incorporates:
    //   MATLAB Function: '<S1>/Swerve Control'
    //   SignalConversion generated from: '<S7>/ SFunction '

    old_position_idx_0 = SwerveControl_B.xhat[0] - SwerveControl_DW.drive[0];
    old_position_idx_1 = SwerveControl_B.xhat_h[0] - SwerveControl_DW.drive[1];
    old_position_idx_2 = SwerveControl_B.xhat_b[0] - SwerveControl_DW.drive[2];
    old_position_idx_3 = SwerveControl_B.xhat_l[0] - SwerveControl_DW.drive[3];
    mode = (((old_position_idx_0 + old_position_idx_1) + old_position_idx_2) +
            old_position_idx_3) / 4.0F;

    // SampleTimeMath: '<S6>/TSamp' incorporates:
    //   MATLAB Function: '<S1>/Swerve Control'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_DW.drive[0] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.TSamp[0] = SwerveControl_B.speed;

    // DiscreteFilter: '<S1>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //   Sum: '<S6>/Diff'
    //   UnitDelay: '<S6>/UD'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.vy = ((SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[0])
                          - SwerveControl_DW.DiscreteFilter_states[0] *
                          SwerveControl_P.DiscreteFilter_DenCoef[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.vx = SwerveControl_B.vy;
    SwerveControl_B.DiscreteFilter[0] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.vy;

    // SampleTimeMath: '<S6>/TSamp' incorporates:
    //   MATLAB Function: '<S1>/Swerve Control'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_DW.drive[1] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.TSamp[1] = SwerveControl_B.speed;

    // DiscreteFilter: '<S1>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //   Sum: '<S6>/Diff'
    //   UnitDelay: '<S6>/UD'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.vy = ((SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[1])
                          - SwerveControl_P.DiscreteFilter_DenCoef[1] *
                          SwerveControl_DW.DiscreteFilter_states[1]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.continuity_cost = SwerveControl_B.vy;
    SwerveControl_B.DiscreteFilter[1] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.vy;

    // SampleTimeMath: '<S6>/TSamp' incorporates:
    //   MATLAB Function: '<S1>/Swerve Control'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_DW.drive[2] *
      SwerveControl_P.TSamp_WtEt;
    SwerveControl_B.TSamp[2] = SwerveControl_B.speed;

    // DiscreteFilter: '<S1>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //   Sum: '<S6>/Diff'
    //   UnitDelay: '<S6>/UD'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.vy = ((SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[2])
                          - SwerveControl_P.DiscreteFilter_DenCoef[1] *
                          SwerveControl_DW.DiscreteFilter_states[2]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.candidate = SwerveControl_B.vy;
    SwerveControl_B.DiscreteFilter[2] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.vy;

    // SampleTimeMath: '<S6>/TSamp' incorporates:
    //   MATLAB Function: '<S1>/Swerve Control'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //
    SwerveControl_B.speed = SwerveControl_DW.drive[3] *
      SwerveControl_P.TSamp_WtEt;

    // DiscreteFilter: '<S1>/Discrete Filter' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //   Sum: '<S6>/Diff'
    //   UnitDelay: '<S6>/UD'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/Diff':
    //
    //   Add in CPU
    //
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_B.vy = ((SwerveControl_B.speed - SwerveControl_DW.UD_DSTATE[3])
                          - SwerveControl_P.DiscreteFilter_DenCoef[1] *
                          SwerveControl_DW.DiscreteFilter_states[3]) /
      SwerveControl_P.DiscreteFilter_DenCoef[0];
    SwerveControl_B.DiscreteFilter[3] = SwerveControl_P.DiscreteFilter_NumCoef *
      SwerveControl_B.vy;

    // Sum: '<S11>/Sum' incorporates:
    //   Constant: '<S1>/Constant1'
    //   Constant: '<S1>/Constant2'
    //   Constant: '<S1>/Constant3'
    //   DiscreteFilter: '<S1>/Discrete Filter'
    //   Gain: '<S17>/Gain'
    //   Gain: '<S17>/Gain1'
    //   Gain: '<S1>/Gain'
    //   MATLAB Function: '<S1>/MATLAB Function'
    //   MATLAB Function: '<S1>/Swerve Control'
    //   Sum: '<S17>/Sum'
    //   Sum: '<S17>/Sum1'

    old_position_idx_0 = (((SwerveControl_DW.drive[0] - SwerveControl_B.xhat[0])
      * SwerveControl_P.Gain_Gain_h - SwerveControl_B.xhat[1]) *
                          SwerveControl_P.Gain1_Gain_b +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[0]) + std::fmin(std::
      fmax((old_position_idx_0 - mode) * static_cast<float>
           (-SwerveControl_P.Constant2_Value) / static_cast<float>
           (SwerveControl_P.Constant1_Value[0]), static_cast<float>
           (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S19>/Saturation'
    if (old_position_idx_0 > SwerveControl_P.Saturation_UpperSat) {
      // Saturate: '<S19>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_UpperSat;
    } else if (old_position_idx_0 < SwerveControl_P.Saturation_LowerSat) {
      // Saturate: '<S19>/Saturation'
      SwerveControl_B.Saturation = SwerveControl_P.Saturation_LowerSat;
    } else {
      // Saturate: '<S19>/Saturation'
      SwerveControl_B.Saturation = old_position_idx_0;
    }

    // End of Saturate: '<S19>/Saturation'

    // Sum: '<S22>/Sum' incorporates:
    //   Constant: '<S1>/Constant1'
    //   Constant: '<S1>/Constant2'
    //   Constant: '<S1>/Constant3'
    //   DiscreteFilter: '<S1>/Discrete Filter'
    //   Gain: '<S1>/Gain'
    //   Gain: '<S28>/Gain'
    //   Gain: '<S28>/Gain1'
    //   MATLAB Function: '<S1>/MATLAB Function'
    //   MATLAB Function: '<S1>/Swerve Control'
    //   Sum: '<S28>/Sum'
    //   Sum: '<S28>/Sum1'

    old_position_idx_0 = (((SwerveControl_DW.drive[1] - SwerveControl_B.xhat_h[0])
      * SwerveControl_P.Gain_Gain_e0 - SwerveControl_B.xhat_h[1]) *
                          SwerveControl_P.Gain1_Gain_kq +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[1]) + std::fmin(std::
      fmax((old_position_idx_1 - mode) * static_cast<float>
           (-SwerveControl_P.Constant2_Value) / static_cast<float>
           (SwerveControl_P.Constant1_Value[1]), static_cast<float>
           (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S30>/Saturation'
    if (old_position_idx_0 > SwerveControl_P.Saturation_UpperSat_h) {
      // Saturate: '<S30>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_UpperSat_h;
    } else if (old_position_idx_0 < SwerveControl_P.Saturation_LowerSat_n) {
      // Saturate: '<S30>/Saturation'
      SwerveControl_B.Saturation_p = SwerveControl_P.Saturation_LowerSat_n;
    } else {
      // Saturate: '<S30>/Saturation'
      SwerveControl_B.Saturation_p = old_position_idx_0;
    }

    // End of Saturate: '<S30>/Saturation'

    // Sum: '<S33>/Sum' incorporates:
    //   Constant: '<S1>/Constant1'
    //   Constant: '<S1>/Constant2'
    //   Constant: '<S1>/Constant3'
    //   DiscreteFilter: '<S1>/Discrete Filter'
    //   Gain: '<S1>/Gain'
    //   Gain: '<S39>/Gain'
    //   Gain: '<S39>/Gain1'
    //   MATLAB Function: '<S1>/MATLAB Function'
    //   MATLAB Function: '<S1>/Swerve Control'
    //   Sum: '<S39>/Sum'
    //   Sum: '<S39>/Sum1'

    old_position_idx_0 = (((SwerveControl_DW.drive[2] - SwerveControl_B.xhat_b[0])
      * SwerveControl_P.Gain_Gain_i - SwerveControl_B.xhat_b[1]) *
                          SwerveControl_P.Gain1_Gain_g +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[2]) + std::fmin(std::
      fmax((old_position_idx_2 - mode) * static_cast<float>
           (-SwerveControl_P.Constant2_Value) / static_cast<float>
           (SwerveControl_P.Constant1_Value[2]), static_cast<float>
           (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S41>/Saturation'
    if (old_position_idx_0 > SwerveControl_P.Saturation_UpperSat_n) {
      // Saturate: '<S41>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_UpperSat_n;
    } else if (old_position_idx_0 < SwerveControl_P.Saturation_LowerSat_m) {
      // Saturate: '<S41>/Saturation'
      SwerveControl_B.Saturation_e = SwerveControl_P.Saturation_LowerSat_m;
    } else {
      // Saturate: '<S41>/Saturation'
      SwerveControl_B.Saturation_e = old_position_idx_0;
    }

    // End of Saturate: '<S41>/Saturation'

    // Sum: '<S44>/Sum' incorporates:
    //   Constant: '<S1>/Constant1'
    //   Constant: '<S1>/Constant2'
    //   Constant: '<S1>/Constant3'
    //   DiscreteFilter: '<S1>/Discrete Filter'
    //   Gain: '<S1>/Gain'
    //   Gain: '<S50>/Gain'
    //   Gain: '<S50>/Gain1'
    //   MATLAB Function: '<S1>/MATLAB Function'
    //   MATLAB Function: '<S1>/Swerve Control'
    //   Sum: '<S50>/Sum'
    //   Sum: '<S50>/Sum1'

    old_position_idx_0 = (((SwerveControl_DW.drive[3] - SwerveControl_B.xhat_l[0])
      * SwerveControl_P.Gain_Gain_n - SwerveControl_B.xhat_l[1]) *
                          SwerveControl_P.Gain1_Gain_e +
                          SwerveControl_P.Gain_Gain_c5 *
                          SwerveControl_B.DiscreteFilter[3]) + std::fmin(std::
      fmax((old_position_idx_3 - mode) * static_cast<float>
           (-SwerveControl_P.Constant2_Value) / static_cast<float>
           (SwerveControl_P.Constant1_Value[3]), static_cast<float>
           (-SwerveControl_P.Constant3_Value)), static_cast<float>
      (SwerveControl_P.Constant3_Value));

    // Saturate: '<S52>/Saturation'
    if (old_position_idx_0 > SwerveControl_P.Saturation_UpperSat_o) {
      // Saturate: '<S52>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_UpperSat_o;
    } else if (old_position_idx_0 < SwerveControl_P.Saturation_LowerSat_ny) {
      // Saturate: '<S52>/Saturation'
      SwerveControl_B.Saturation_f = SwerveControl_P.Saturation_LowerSat_ny;
    } else {
      // Saturate: '<S52>/Saturation'
      SwerveControl_B.Saturation_f = old_position_idx_0;
    }

    // End of Saturate: '<S52>/Saturation'
    // Constant: '<S1>/Constant4'
    SwerveControl_B.Constant4 = SwerveControl_P.Constant4_Value;

    // SignalConversion generated from: '<S1>/dm_kp'
    SwerveControl_B.OutportBufferFordm_kp[0] = SwerveControl_B.Constant4;
    SwerveControl_B.OutportBufferFordm_kp[1] = SwerveControl_B.Constant4;
    SwerveControl_B.OutportBufferFordm_kp[2] = SwerveControl_B.Constant4;
    SwerveControl_B.OutportBufferFordm_kp[3] = SwerveControl_B.Constant4;

    // Constant: '<S1>/Constant5'
    SwerveControl_B.Constant5 = SwerveControl_P.Constant5_Value;

    // SignalConversion generated from: '<S1>/dm_kd'
    SwerveControl_B.OutportBufferFordm_kd[0] = SwerveControl_B.Constant5;
    SwerveControl_B.OutportBufferFordm_kd[1] = SwerveControl_B.Constant5;
    SwerveControl_B.OutportBufferFordm_kd[2] = SwerveControl_B.Constant5;
    SwerveControl_B.OutportBufferFordm_kd[3] = SwerveControl_B.Constant5;

    // Sum: '<S18>/Add1' incorporates:
    //   Gain: '<S18>/Gain2'
    //   UnitDelay: '<S18>/Unit Delay'

    SwerveControl_B.error = SwerveControl_P.Gain2_Gain_h[0] *
      SwerveControl_DW.UnitDelay_DSTATE[0] + SwerveControl_DW.UnitDelay_DSTATE[1]
      * SwerveControl_P.Gain2_Gain_h[2];
    mode = SwerveControl_DW.UnitDelay_DSTATE[0] * SwerveControl_P.Gain2_Gain_h[1]
      + SwerveControl_DW.UnitDelay_DSTATE[1] * SwerveControl_P.Gain2_Gain_h[3];

    // Update for UnitDelay: '<S18>/Unit Delay' incorporates:
    //   Delay: '<S11>/Delay'
    //   Gain: '<S18>/Gain2'
    //   Gain: '<S18>/Gain3'
    //   Gain: '<S18>/Gain4'
    //   Sum: '<S18>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[0] = (SwerveControl_P.Gain3_Gain_i[0] *
      SwerveControl_DW.Delay_DSTATE_b[0U] + SwerveControl_P.Gain4_Gain_d[0] *
      rtb_Subtract) + SwerveControl_B.error;

    // Sum: '<S29>/Add1' incorporates:
    //   Gain: '<S29>/Gain2'
    //   UnitDelay: '<S29>/Unit Delay'

    SwerveControl_B.error = SwerveControl_P.Gain2_Gain_g[0] *
      SwerveControl_DW.UnitDelay_DSTATE_p[0] +
      SwerveControl_DW.UnitDelay_DSTATE_p[1] * SwerveControl_P.Gain2_Gain_g[2];

    // Update for UnitDelay: '<S18>/Unit Delay' incorporates:
    //   Delay: '<S11>/Delay'
    //   Gain: '<S18>/Gain2'
    //   Gain: '<S18>/Gain3'
    //   Gain: '<S18>/Gain4'
    //   Sum: '<S18>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE[1] = (SwerveControl_DW.Delay_DSTATE_b[0U] *
      SwerveControl_P.Gain3_Gain_i[1] + SwerveControl_P.Gain4_Gain_d[1] *
      rtb_Subtract) + mode;

    // Sum: '<S29>/Add1' incorporates:
    //   Gain: '<S29>/Gain2'
    //   UnitDelay: '<S29>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_p[0] *
      SwerveControl_P.Gain2_Gain_g[1] + SwerveControl_DW.UnitDelay_DSTATE_p[1] *
      SwerveControl_P.Gain2_Gain_g[3];

    // Update for UnitDelay: '<S29>/Unit Delay' incorporates:
    //   Delay: '<S22>/Delay'
    //   Gain: '<S29>/Gain2'
    //   Gain: '<S29>/Gain3'
    //   Gain: '<S29>/Gain4'
    //   Sum: '<S29>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[0] = (SwerveControl_P.Gain3_Gain_p[0] *
      SwerveControl_DW.Delay_DSTATE_g[0U] + SwerveControl_P.Gain4_Gain_c[0] *
      rtb_Subtract_jp) + SwerveControl_B.error;

    // Sum: '<S40>/Add1' incorporates:
    //   Gain: '<S40>/Gain2'
    //   UnitDelay: '<S40>/Unit Delay'

    SwerveControl_B.error = SwerveControl_P.Gain2_Gain_b[0] *
      SwerveControl_DW.UnitDelay_DSTATE_m[0] +
      SwerveControl_DW.UnitDelay_DSTATE_m[1] * SwerveControl_P.Gain2_Gain_b[2];

    // Update for UnitDelay: '<S29>/Unit Delay' incorporates:
    //   Delay: '<S22>/Delay'
    //   Gain: '<S29>/Gain2'
    //   Gain: '<S29>/Gain3'
    //   Gain: '<S29>/Gain4'
    //   Sum: '<S29>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_p[1] = (SwerveControl_DW.Delay_DSTATE_g[0U]
      * SwerveControl_P.Gain3_Gain_p[1] + SwerveControl_P.Gain4_Gain_c[1] *
      rtb_Subtract_jp) + mode;

    // Sum: '<S40>/Add1' incorporates:
    //   Gain: '<S40>/Gain2'
    //   UnitDelay: '<S40>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_m[0] *
      SwerveControl_P.Gain2_Gain_b[1] + SwerveControl_DW.UnitDelay_DSTATE_m[1] *
      SwerveControl_P.Gain2_Gain_b[3];

    // Update for UnitDelay: '<S40>/Unit Delay' incorporates:
    //   Delay: '<S33>/Delay'
    //   Gain: '<S40>/Gain2'
    //   Gain: '<S40>/Gain3'
    //   Gain: '<S40>/Gain4'
    //   Sum: '<S40>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[0] = (SwerveControl_P.Gain3_Gain_o[0] *
      SwerveControl_DW.Delay_DSTATE_l[0U] + SwerveControl_P.Gain4_Gain_g[0] *
      rtb_Subtract_g) + SwerveControl_B.error;

    // Sum: '<S51>/Add1' incorporates:
    //   Gain: '<S51>/Gain2'
    //   UnitDelay: '<S51>/Unit Delay'

    SwerveControl_B.error = SwerveControl_P.Gain2_Gain[0] *
      SwerveControl_DW.UnitDelay_DSTATE_mk[0] +
      SwerveControl_DW.UnitDelay_DSTATE_mk[1] * SwerveControl_P.Gain2_Gain[2];

    // Update for UnitDelay: '<S40>/Unit Delay' incorporates:
    //   Delay: '<S33>/Delay'
    //   Gain: '<S40>/Gain2'
    //   Gain: '<S40>/Gain3'
    //   Gain: '<S40>/Gain4'
    //   Sum: '<S40>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_m[1] = (SwerveControl_DW.Delay_DSTATE_l[0U]
      * SwerveControl_P.Gain3_Gain_o[1] + SwerveControl_P.Gain4_Gain_g[1] *
      rtb_Subtract_g) + mode;

    // Sum: '<S51>/Add1' incorporates:
    //   Gain: '<S51>/Gain2'
    //   UnitDelay: '<S51>/Unit Delay'

    mode = SwerveControl_DW.UnitDelay_DSTATE_mk[0] * SwerveControl_P.Gain2_Gain
      [1] + SwerveControl_DW.UnitDelay_DSTATE_mk[1] *
      SwerveControl_P.Gain2_Gain[3];

    // Update for UnitDelay: '<S51>/Unit Delay' incorporates:
    //   Delay: '<S44>/Delay'
    //   Gain: '<S51>/Gain2'
    //   Gain: '<S51>/Gain3'
    //   Gain: '<S51>/Gain4'
    //   Sum: '<S51>/Add1'

    SwerveControl_DW.UnitDelay_DSTATE_mk[0] = (SwerveControl_P.Gain3_Gain[0] *
      SwerveControl_DW.Delay_DSTATE[0U] + SwerveControl_P.Gain4_Gain[0] *
      rtb_Subtract_a) + SwerveControl_B.error;
    SwerveControl_DW.UnitDelay_DSTATE_mk[1] = (SwerveControl_DW.Delay_DSTATE[0U]
      * SwerveControl_P.Gain3_Gain[1] + SwerveControl_P.Gain4_Gain[1] *
      rtb_Subtract_a) + mode;

    // Update for UnitDelay: '<S6>/UD' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[0] = SwerveControl_B.TSamp[0];

    // Update for DiscreteFilter: '<S1>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[0] = SwerveControl_B.vx;

    // Update for UnitDelay: '<S6>/UD' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[1] = SwerveControl_B.TSamp[1];

    // Update for DiscreteFilter: '<S1>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[1] = SwerveControl_B.continuity_cost;

    // Update for UnitDelay: '<S6>/UD' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[2] = SwerveControl_B.TSamp[2];

    // Update for DiscreteFilter: '<S1>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[2] = SwerveControl_B.candidate;

    // Update for UnitDelay: '<S6>/UD' incorporates:
    //   SampleTimeMath: '<S6>/TSamp'
    //
    //  About '<S6>/TSamp':
    //   y = u * K where K = 1 / ( w * Ts )
    //    *
    //  Block description for '<S6>/UD':
    //
    //   Store in Global RAM

    SwerveControl_DW.UD_DSTATE[3] = SwerveControl_B.speed;

    // Update for DiscreteFilter: '<S1>/Discrete Filter'
    SwerveControl_DW.DiscreteFilter_states[3] = SwerveControl_B.vy;

    // Update for Delay: '<S44>/Delay'
    SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_DW.Delay_DSTATE[1];
    SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_B.Saturation_f;

    // Update for Delay: '<S33>/Delay'
    SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_DW.Delay_DSTATE_l[1];
    SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_B.Saturation_e;

    // Update for Delay: '<S22>/Delay'
    SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_DW.Delay_DSTATE_g[1];
    SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_B.Saturation_p;

    // Update for Delay: '<S11>/Delay'
    SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_DW.Delay_DSTATE_b[1];
    SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_B.Saturation;
    srUpdateBC(SwerveControl_DW.Subsystem_SubsysRanBC);
  } else if (SwerveControl_DW.Subsystem_MODE) {
    // Disable for Saturate: '<S19>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S30>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S41>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

    // Disable for Saturate: '<S52>/Saturation' incorporates:
    //   Outport: '<S1>/DJI_Current'

    SwerveControl_B.Saturation_f = SwerveControl_P.DJI_Current_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[0] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[0] = SwerveControl_P.steer_ff_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kp' incorporates:
    //   Outport: '<S1>/dm_kp'

    SwerveControl_B.OutportBufferFordm_kp[0] = SwerveControl_P.dm_kp_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kd' incorporates:
    //   Outport: '<S1>/dm_kd'

    SwerveControl_B.OutportBufferFordm_kd[0] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[1] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[1] = SwerveControl_P.steer_ff_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kp' incorporates:
    //   Outport: '<S1>/dm_kp'

    SwerveControl_B.OutportBufferFordm_kp[1] = SwerveControl_P.dm_kp_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kd' incorporates:
    //   Outport: '<S1>/dm_kd'

    SwerveControl_B.OutportBufferFordm_kd[1] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[2] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[2] = SwerveControl_P.steer_ff_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kp' incorporates:
    //   Outport: '<S1>/dm_kp'

    SwerveControl_B.OutportBufferFordm_kp[2] = SwerveControl_P.dm_kp_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kd' incorporates:
    //   Outport: '<S1>/dm_kd'

    SwerveControl_B.OutportBufferFordm_kd[2] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/raw_command'
    SwerveControl_B.raw_command[3] = SwerveControl_P.raw_command_Y0;

    // Disable for Outport: '<S1>/steer_ff'
    SwerveControl_B.steer_ff[3] = SwerveControl_P.steer_ff_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kp' incorporates:
    //   Outport: '<S1>/dm_kp'

    SwerveControl_B.OutportBufferFordm_kp[3] = SwerveControl_P.dm_kp_Y0;

    // Disable for SignalConversion generated from: '<S1>/dm_kd' incorporates:
    //   Outport: '<S1>/dm_kd'

    SwerveControl_B.OutportBufferFordm_kd[3] = SwerveControl_P.dm_kd_Y0;

    // Disable for Outport: '<S1>/ready'
    SwerveControl_B.ready = SwerveControl_P.ready_Y0;
    SwerveControl_DW.Subsystem_MODE = false;
  }

  // End of Inport generated from: '<Root>/In Bus Element3'
  // End of Outputs for SubSystem: '<Root>/Subsystem'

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
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[0] =
    SwerveControl_B.OutportBufferFordm_kp[0];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[0] =
    SwerveControl_B.OutportBufferFordm_kd[0];

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[1] = SwerveControl_B.raw_command[1];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[1] = SwerveControl_B.steer_ff[1];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[1] =
    SwerveControl_B.OutportBufferFordm_kp[1];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[1] =
    SwerveControl_B.OutportBufferFordm_kd[1];

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[2] = SwerveControl_B.raw_command[2];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[2] = SwerveControl_B.steer_ff[2];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[2] =
    SwerveControl_B.OutportBufferFordm_kp[2];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[2] =
    SwerveControl_B.OutportBufferFordm_kd[2];

  // Outport generated from: '<Root>/Out Bus Element'
  SwerveControl_Y.Chassis_Output_Bus_dm_p_cmd[3] = SwerveControl_B.raw_command[3];

  // Outport generated from: '<Root>/Out Bus Element2'
  SwerveControl_Y.Chassis_Output_Bus_dm_v_des[3] = SwerveControl_B.steer_ff[3];

  // Outport generated from: '<Root>/Out Bus Element3'
  SwerveControl_Y.Chassis_Output_Bus_dm_kp[3] =
    SwerveControl_B.OutportBufferFordm_kp[3];

  // Outport generated from: '<Root>/Out Bus Element4'
  SwerveControl_Y.Chassis_Output_Bus_dm_kd[3] =
    SwerveControl_B.OutportBufferFordm_kd[3];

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
  (&SwerveControl_M)->Sizes.checksums[0] = (3356759904U);
  (&SwerveControl_M)->Sizes.checksums[1] = (469343921U);
  (&SwerveControl_M)->Sizes.checksums[2] = (2611834480U);
  (&SwerveControl_M)->Sizes.checksums[3] = (1652966753U);

  {
    static const sysRanDType rtAlwaysEnabled{ SUBSYS_RAN_BC_ENABLE };

    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[7];
    (&SwerveControl_M)->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = (sysRanDType *)&SwerveControl_DW.Subsystem_SubsysRanBC;
    systemRan[2] = (sysRanDType *)&SwerveControl_DW.Subsystem_SubsysRanBC;
    systemRan[3] = (sysRanDType *)&SwerveControl_DW.Subsystem_SubsysRanBC;
    systemRan[4] = (sysRanDType *)&SwerveControl_DW.Subsystem_SubsysRanBC;
    systemRan[5] = (sysRanDType *)&SwerveControl_DW.Subsystem_SubsysRanBC;
    systemRan[6] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr((&SwerveControl_M)->extModeInfo,
      &(&SwerveControl_M)->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr((&SwerveControl_M)->extModeInfo, (&SwerveControl_M)
                        ->Sizes.checksums);
    rteiSetTPtr((&SwerveControl_M)->extModeInfo, rtmGetTPtr((&SwerveControl_M)));
  }

  // InitializeConditions for UnitDelay: '<S18>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[0] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S29>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[0] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S40>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[0] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S51>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[0] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S18>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE[1] =
    SwerveControl_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S29>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_p[1] =
    SwerveControl_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for UnitDelay: '<S40>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_m[1] =
    SwerveControl_P.UnitDelay_InitialCondition_e;

  // InitializeConditions for UnitDelay: '<S51>/Unit Delay'
  SwerveControl_DW.UnitDelay_DSTATE_mk[1] =
    SwerveControl_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S6>/UD'
  //
  //  Block description for '<S6>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[0] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[0] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S6>/UD'
  //
  //  Block description for '<S6>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[1] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[1] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S6>/UD'
  //
  //  Block description for '<S6>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[2] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[2] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for UnitDelay: '<S6>/UD'
  //
  //  Block description for '<S6>/UD':
  //
  //   Store in Global RAM

  SwerveControl_DW.UD_DSTATE[3] =
    SwerveControl_P.DiscreteDerivative_ICPrevScaled;

  // InitializeConditions for DiscreteFilter: '<S1>/Discrete Filter'
  SwerveControl_DW.DiscreteFilter_states[3] =
    SwerveControl_P.DiscreteFilter_InitialStates;

  // InitializeConditions for Delay: '<S44>/Delay'
  SwerveControl_DW.Delay_DSTATE[0] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S33>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[0] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S22>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[0] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S11>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[0] = SwerveControl_P.Delay_InitialCondition_d;

  // InitializeConditions for Delay: '<S44>/Delay'
  SwerveControl_DW.Delay_DSTATE[1] = SwerveControl_P.Delay_InitialCondition;

  // InitializeConditions for Delay: '<S33>/Delay'
  SwerveControl_DW.Delay_DSTATE_l[1] = SwerveControl_P.Delay_InitialCondition_m;

  // InitializeConditions for Delay: '<S22>/Delay'
  SwerveControl_DW.Delay_DSTATE_g[1] = SwerveControl_P.Delay_InitialCondition_j;

  // InitializeConditions for Delay: '<S11>/Delay'
  SwerveControl_DW.Delay_DSTATE_b[1] = SwerveControl_P.Delay_InitialCondition_d;

  // SystemInitialize for Saturate: '<S19>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S30>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_p = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S41>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_e = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Saturate: '<S52>/Saturation' incorporates:
  //   Outport: '<S1>/DJI_Current'

  SwerveControl_B.Saturation_f = SwerveControl_P.DJI_Current_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[0] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[0] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kp' incorporates:
  //   Outport: '<S1>/dm_kp'

  SwerveControl_B.OutportBufferFordm_kp[0] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kd' incorporates:
  //   Outport: '<S1>/dm_kd'

  SwerveControl_B.OutportBufferFordm_kd[0] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[1] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[1] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kp' incorporates:
  //   Outport: '<S1>/dm_kp'

  SwerveControl_B.OutportBufferFordm_kp[1] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kd' incorporates:
  //   Outport: '<S1>/dm_kd'

  SwerveControl_B.OutportBufferFordm_kd[1] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[2] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[2] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kp' incorporates:
  //   Outport: '<S1>/dm_kp'

  SwerveControl_B.OutportBufferFordm_kp[2] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kd' incorporates:
  //   Outport: '<S1>/dm_kd'

  SwerveControl_B.OutportBufferFordm_kd[2] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/raw_command'
  SwerveControl_B.raw_command[3] = SwerveControl_P.raw_command_Y0;

  // SystemInitialize for Outport: '<S1>/steer_ff'
  SwerveControl_B.steer_ff[3] = SwerveControl_P.steer_ff_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kp' incorporates:
  //   Outport: '<S1>/dm_kp'

  SwerveControl_B.OutportBufferFordm_kp[3] = SwerveControl_P.dm_kp_Y0;

  // SystemInitialize for SignalConversion generated from: '<S1>/dm_kd' incorporates:
  //   Outport: '<S1>/dm_kd'

  SwerveControl_B.OutportBufferFordm_kd[3] = SwerveControl_P.dm_kd_Y0;

  // SystemInitialize for Outport: '<S1>/ready'
  SwerveControl_B.ready = SwerveControl_P.ready_Y0;

  // End of SystemInitialize for SubSystem: '<Root>/Subsystem'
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
