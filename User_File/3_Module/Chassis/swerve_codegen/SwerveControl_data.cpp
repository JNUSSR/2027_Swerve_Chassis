//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl_data.cpp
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

// Block parameters (default storage)
SwerveController::P_SwerveControl_T SwerveController::SwerveControl_P{
  // Mask Parameter: DiscreteDerivative_ICPrevScaled
  //  Referenced by: '<S6>/UD'

  0.0F,

  // Mask Parameter: PIDController_LowerSaturationLi
  //  Referenced by: '<S96>/Saturation'

  -1.0F,

  // Mask Parameter: PIDController_P
  //  Referenced by: '<S94>/Proportional Gain'

  2.5F,

  // Mask Parameter: PIDController_UpperSaturationLi
  //  Referenced by: '<S96>/Saturation'

  1.0F,

  // Expression: 30
  //  Referenced by: '<S1>/Constant2'

  30.0,

  // Expression: 0.1
  //  Referenced by: '<S1>/Constant3'

  0.1,

  // Expression: [1080; 1080; 1080;1080]
  //  Referenced by: '<S1>/Constant1'

  { 1080.0, 1080.0, 1080.0, 1080.0 },

  // Computed Parameter: Constant_Value
  //  Referenced by: '<S1>/Constant'

  0.0F,

  // Computed Parameter: DJI_Current_Y0
  //  Referenced by: '<S1>/DJI_Current'

  0.0F,

  // Computed Parameter: raw_command_Y0
  //  Referenced by: '<S1>/raw_command'

  0.0F,

  // Computed Parameter: steer_ff_Y0
  //  Referenced by: '<S1>/steer_ff'

  0.0F,

  // Computed Parameter: dm_kp_Y0
  //  Referenced by: '<S1>/dm_kp'

  0.0F,

  // Computed Parameter: dm_kd_Y0
  //  Referenced by: '<S1>/dm_kd'

  0.0F,

  // Computed Parameter: UnitDelay_InitialCondition
  //  Referenced by: '<S18>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain
  //  Referenced by: '<S18>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain
  //  Referenced by: '<S18>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: UnitDelay_InitialCondition_o
  //  Referenced by: '<S29>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain_e
  //  Referenced by: '<S29>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain_a
  //  Referenced by: '<S29>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: UnitDelay_InitialCondition_e
  //  Referenced by: '<S40>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain_o
  //  Referenced by: '<S40>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain_k
  //  Referenced by: '<S40>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: UnitDelay_InitialCondition_l
  //  Referenced by: '<S51>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain_c
  //  Referenced by: '<S51>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain_aw
  //  Referenced by: '<S51>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: DeadZone_Start
  //  Referenced by: '<S1>/Dead Zone'

  -0.005F,

  // Computed Parameter: DeadZone_End
  //  Referenced by: '<S1>/Dead Zone'

  0.005F,

  // Expression: swerve_control_offset()
  //  Referenced by: '<S1>/Steering Offset'

  { 0.026F, 0.0364F, 0.029F, -0.075F },

  // Computed Parameter: TSamp_WtEt
  //  Referenced by: '<S6>/TSamp'

  1000.0F,

  // Computed Parameter: DiscreteFilter_NumCoef
  //  Referenced by: '<S1>/Discrete Filter'

  0.7F,

  // Computed Parameter: DiscreteFilter_DenCoef
  //  Referenced by: '<S1>/Discrete Filter'

  { 1.0F, -0.3F },

  // Computed Parameter: DiscreteFilter_InitialStates
  //  Referenced by: '<S1>/Discrete Filter'

  0.0F,

  // Computed Parameter: Gain_Gain_c5
  //  Referenced by: '<S1>/Gain'

  0.000934579468F,

  // Computed Parameter: Gain4_Gain
  //  Referenced by: '<S51>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition
  //  Referenced by: '<S44>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain
  //  Referenced by: '<S51>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain
  //  Referenced by: '<S51>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain4_Gain_g
  //  Referenced by: '<S40>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition_m
  //  Referenced by: '<S33>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain_o
  //  Referenced by: '<S40>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain_b
  //  Referenced by: '<S40>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain4_Gain_c
  //  Referenced by: '<S29>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition_j
  //  Referenced by: '<S22>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain_p
  //  Referenced by: '<S29>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain_g
  //  Referenced by: '<S29>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain4_Gain_d
  //  Referenced by: '<S18>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition_d
  //  Referenced by: '<S11>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain_i
  //  Referenced by: '<S18>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain_h
  //  Referenced by: '<S18>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain_Gain_h
  //  Referenced by: '<S17>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_b
  //  Referenced by: '<S17>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat
  //  Referenced by: '<S19>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat
  //  Referenced by: '<S19>/Saturation'

  -10.0F,

  // Computed Parameter: Gain_Gain_e0
  //  Referenced by: '<S28>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_kq
  //  Referenced by: '<S28>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat_h
  //  Referenced by: '<S30>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat_n
  //  Referenced by: '<S30>/Saturation'

  -10.0F,

  // Computed Parameter: Gain_Gain_i
  //  Referenced by: '<S39>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_g
  //  Referenced by: '<S39>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat_n
  //  Referenced by: '<S41>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat_m
  //  Referenced by: '<S41>/Saturation'

  -10.0F,

  // Computed Parameter: Gain_Gain_n
  //  Referenced by: '<S50>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_e
  //  Referenced by: '<S50>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat_o
  //  Referenced by: '<S52>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat_ny
  //  Referenced by: '<S52>/Saturation'

  -10.0F,

  // Computed Parameter: Constant4_Value
  //  Referenced by: '<S1>/Constant4'

  3.0F,

  // Computed Parameter: Constant5_Value
  //  Referenced by: '<S1>/Constant5'

  0.1F,

  // Computed Parameter: Gain_Gain_eq
  //  Referenced by: '<Root>/Gain'

  1.0F,

  // Computed Parameter: Gain1_Gain_h
  //  Referenced by: '<Root>/Gain1'

  1.0F,

  // Computed Parameter: ready_Y0
  //  Referenced by: '<S1>/ready'

  false
};

//
// File trailer for generated code.
//
// [EOF]
//
