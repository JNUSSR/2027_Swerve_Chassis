//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl_data.cpp
//
// Code generated for Simulink model 'SwerveControl'.
//
// Model version                  : 1.26
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Wed Dec 16 14:44:03 2026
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
  // Mask Parameter: u_Swerve_Kinematics_ChassisLeng
  //  Referenced by: '<S3>/Swerve Control'

  0.68F,

  // Mask Parameter: u_Swerve_Kinematics_ChassisWidt
  //  Referenced by: '<S3>/Swerve Control'

  0.68F,

  // Mask Parameter: u_Swerve_Kinematics_DriveAccele
  //  Referenced by: '<S3>/Swerve Control'

  800.0F,

  // Mask Parameter: u_Swerve_Kinematics_DriveMaxSpe
  //  Referenced by: '<S3>/Swerve Control'

  800.0F,

  // Mask Parameter: u_Swerve_Kinematics_GearRatio
  //  Referenced by: '<S3>/Swerve Control'

  19.2032089F,

  // Mask Parameter: u_Swerve_Kinematics_HomeDwellTi
  //  Referenced by: '<S3>/Swerve Control'

  0.05F,

  // Mask Parameter: u_Swerve_Kinematics_HomeRate
  //  Referenced by: '<S3>/Swerve Control'

  2.0F,

  // Mask Parameter: u_Swerve_Kinematics_HomeToleran
  //  Referenced by: '<S3>/Swerve Control'

  0.05F,

  // Mask Parameter: DiscreteDerivative_ICPrevScaled
  //  Referenced by: '<S66>/UD'

  0.0F,

  // Mask Parameter: PIDController_LowerSaturationLi
  //  Referenced by: '<S48>/Saturation'

  -1.0F,

  // Mask Parameter: PIDController_P
  //  Referenced by: '<S46>/Proportional Gain'

  2.5F,

  // Mask Parameter: u_Swerve_Kinematics_SteerFFGain
  //  Referenced by: '<S3>/Swerve Control'

  0.4F,

  // Mask Parameter: u_Swerve_Kinematics_SteerKd
  //  Referenced by: '<S3>/Swerve Control'

  0.1F,

  // Mask Parameter: u_Swerve_Kinematics_SteerKp
  //  Referenced by: '<S3>/Swerve Control'

  3.0F,

  // Mask Parameter: u_Swerve_Kinematics_SteerRate
  //  Referenced by: '<S3>/Swerve Control'

  10.0F,

  // Mask Parameter: u_Swerve_Kinematics_SteeringOff
  //  Referenced by: '<S3>/Swerve Control'

  { 0.026F, 0.0364F, 0.029F, -0.075F },

  // Mask Parameter: PIDController_UpperSaturationLi
  //  Referenced by: '<S48>/Saturation'

  1.0F,

  // Mask Parameter: u_Swerve_Kinematics_WheelRadius
  //  Referenced by: '<S3>/Swerve Control'

  0.05F,

  // Expression: 30
  //  Referenced by: '<S65>/Constant2'

  30.0,

  // Expression: 0.1
  //  Referenced by: '<S65>/Constant3'

  0.1,

  // Expression: [1080; 1080; 1080;1080]
  //  Referenced by: '<S65>/Constant1'

  { 1080.0, 1080.0, 1080.0, 1080.0 },

  // Computed Parameter: Constant_Value
  //  Referenced by: '<S2>/Constant'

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
  //  Referenced by: '<S74>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain
  //  Referenced by: '<S74>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain
  //  Referenced by: '<S74>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: UnitDelay_InitialCondition_o
  //  Referenced by: '<S85>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain_e
  //  Referenced by: '<S85>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain_a
  //  Referenced by: '<S85>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: UnitDelay_InitialCondition_e
  //  Referenced by: '<S96>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain_o
  //  Referenced by: '<S96>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain_k
  //  Referenced by: '<S96>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: UnitDelay_InitialCondition_l
  //  Referenced by: '<S107>/Unit Delay'

  0.0F,

  // Computed Parameter: Gain_Gain_c
  //  Referenced by: '<S107>/Gain'

  { 1.0F, 0.0F },

  // Computed Parameter: Gain1_Gain_aw
  //  Referenced by: '<S107>/Gain1'

  { 0.273850977F, 21.8614597F },

  // Computed Parameter: DeadZone_Start
  //  Referenced by: '<S2>/Dead Zone'

  -0.005F,

  // Computed Parameter: DeadZone_End
  //  Referenced by: '<S2>/Dead Zone'

  0.005F,

  // Computed Parameter: TSamp_WtEt
  //  Referenced by: '<S66>/TSamp'

  1000.0F,

  // Computed Parameter: DiscreteFilter_NumCoef
  //  Referenced by: '<S60>/Discrete Filter'

  0.7F,

  // Computed Parameter: DiscreteFilter_DenCoef
  //  Referenced by: '<S60>/Discrete Filter'

  { 1.0F, -0.3F },

  // Computed Parameter: DiscreteFilter_InitialStates
  //  Referenced by: '<S60>/Discrete Filter'

  0.0F,

  // Computed Parameter: Gain_Gain_c5
  //  Referenced by: '<S60>/Gain'

  0.000934579468F,

  // Computed Parameter: Gain4_Gain
  //  Referenced by: '<S107>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition
  //  Referenced by: '<S100>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain
  //  Referenced by: '<S107>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain
  //  Referenced by: '<S107>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain4_Gain_g
  //  Referenced by: '<S96>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition_m
  //  Referenced by: '<S89>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain_o
  //  Referenced by: '<S96>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain_b
  //  Referenced by: '<S96>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain4_Gain_c
  //  Referenced by: '<S85>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition_j
  //  Referenced by: '<S78>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain_p
  //  Referenced by: '<S85>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain_g
  //  Referenced by: '<S85>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain4_Gain_d
  //  Referenced by: '<S74>/Gain4'

  { 0.295712411F, 21.8614597F },

  // Computed Parameter: Delay_InitialCondition_d
  //  Referenced by: '<S67>/Delay'

  0.0F,

  // Computed Parameter: Gain3_Gain_i
  //  Referenced by: '<S74>/Gain3'

  { 1.08F, 0.0F },

  // Computed Parameter: Gain2_Gain_h
  //  Referenced by: '<S74>/Gain2'

  { 1.0F, 0.0F, 0.001F, 1.0F },

  // Computed Parameter: Gain_Gain_h
  //  Referenced by: '<S73>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_b
  //  Referenced by: '<S73>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat
  //  Referenced by: '<S75>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat
  //  Referenced by: '<S75>/Saturation'

  -10.0F,

  // Computed Parameter: Gain_Gain_e0
  //  Referenced by: '<S84>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_kq
  //  Referenced by: '<S84>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat_h
  //  Referenced by: '<S86>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat_n
  //  Referenced by: '<S86>/Saturation'

  -10.0F,

  // Computed Parameter: Gain_Gain_i
  //  Referenced by: '<S95>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_g
  //  Referenced by: '<S95>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat_n
  //  Referenced by: '<S97>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat_m
  //  Referenced by: '<S97>/Saturation'

  -10.0F,

  // Computed Parameter: Gain_Gain_n
  //  Referenced by: '<S106>/Gain'

  50.0F,

  // Computed Parameter: Gain1_Gain_e
  //  Referenced by: '<S106>/Gain1'

  0.00092592591F,

  // Computed Parameter: Saturation_UpperSat_o
  //  Referenced by: '<S108>/Saturation'

  10.0F,

  // Computed Parameter: Saturation_LowerSat_ny
  //  Referenced by: '<S108>/Saturation'

  -10.0F,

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
