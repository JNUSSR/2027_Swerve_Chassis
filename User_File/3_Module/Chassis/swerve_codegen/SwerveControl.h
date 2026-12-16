//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.h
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
#ifndef SwerveControl_h_
#define SwerveControl_h_
#include <stdbool.h>
#include <stdint.h>
#include <cmath>
#include "complex_types.h"
#include "rtw_extmode.h"
#include "sysran_types.h"
#include "rt_nonfinite.h"
#include "SwerveControl_types.h"

extern "C"
{

#include "rtGetInf.h"

}

extern "C"
{

#include "rtGetNaN.h"

}

// Macros for accessing real-time model data structure
#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   ((rtm)->Timing.taskTime0)
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                (&(rtm)->Timing.taskTime0)
#endif

// Class declaration for model SwerveControl
class SwerveController final
{
  // public data and function members
 public:
  // Block signals (default storage)
  struct B_SwerveControl_T {
    float dji_current[4];
    float Gain;                        // '<Root>/Gain'
    float Gain1;                       // '<Root>/Gain1'
    float xhat[2];                     // '<S74>/Add'
    float xhat_h[2];                   // '<S85>/Add'
    float xhat_b[2];                   // '<S96>/Add'
    float xhat_l[2];                   // '<S107>/Add'
    float TmpSignalConversionAtTAQSigLogg[8];
    // '<S4>/TmpSignal ConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_0Inport1' 
    float DiscreteFilter[4];           // '<S60>/Discrete Filter'
    float Saturation;                  // '<S75>/Saturation'
    float Saturation_p;                // '<S86>/Saturation'
    float Saturation_e;                // '<S97>/Saturation'
    float Saturation_f;                // '<S108>/Saturation'
    float raw_command[4];              // '<S3>/Swerve Control'
    float steer_ff[4];                 // '<S3>/Swerve Control'
    float dm_kp[4];                    // '<S3>/Swerve Control'
    float dm_kd[4];                    // '<S3>/Swerve Control'
    float theta_actual[4];
    float x[4];
    float y[4];
    float target_yaw;                  // '<S2>/Heading_StateMachine'
    float vx;
    float vy;
    float speed;
    float error;
    float continuity_cost;
    float candidate;
    float distance;
    int32_t b_i;
    int32_t continuing_k;
    int32_t k;
    bool ready;                        // '<S3>/Swerve Control'
  };

  // Block states (default storage) for system '<Root>'
  struct DW_SwerveControl_T {
    struct {
      void *LoggedData[2];
    } Scope_PWORK;                     // '<Root>/Scope'

    struct {
      void *LoggedData;
    } Scope_ADRC_Xhat_PWORK;           // '<S4>/Scope_ADRC_Xhat'

    struct {
      void *LoggedData;
    } Scope_DriveAccelFF_PWORK;        // '<S60>/Scope_DriveAccelFF'

    struct {
      void *LoggedData[2];
    } Scope_HeadingTrack_PWORK;        // '<S2>/Scope_HeadingTrack'

    struct {
      void *LoggedData[4];
    } Scope_DriveVel_PWORK;            // '<S4>/Scope_DriveVel'

    float UnitDelay_DSTATE[2];         // '<S74>/Unit Delay'
    float UnitDelay_DSTATE_p[2];       // '<S85>/Unit Delay'
    float UnitDelay_DSTATE_m[2];       // '<S96>/Unit Delay'
    float UnitDelay_DSTATE_mk[2];      // '<S107>/Unit Delay'
    float UD_DSTATE[4];                // '<S66>/UD'
    float DiscreteFilter_states[4];    // '<S60>/Discrete Filter'
    float Delay_DSTATE[2];             // '<S100>/Delay'
    float Delay_DSTATE_l[2];           // '<S89>/Delay'
    float Delay_DSTATE_g[2];           // '<S78>/Delay'
    float Delay_DSTATE_b[2];           // '<S67>/Delay'
    float position[4];                 // '<S3>/Swerve Control'
    float target[4];                   // '<S3>/Swerve Control'
    float drive[4];                    // '<S3>/Swerve Control'
    float yaw_latch;                   // '<S2>/Heading_StateMachine'
    uint32_t dwell;                    // '<S3>/Swerve Control'
    uint16_t settle_ticks;             // '<S2>/Heading_StateMachine'
    int8_t Chassis_Control_Enabled_SubsysR;// '<Root>/Chassis_Control_Enabled'
    bool position_not_empty;           // '<S3>/Swerve Control'
    bool holding[4];                   // '<S3>/Swerve Control'
    bool homed;                        // '<S3>/Swerve Control'
    bool yaw_latch_not_empty;          // '<S2>/Heading_StateMachine'
    bool Chassis_Control_Enabled_MODE; // '<Root>/Chassis_Control_Enabled'
  };

  // External inputs (root inport signals with default storage)
  struct ExtU_SwerveControl_T {
    bool Chassis_Input_Bus_enable;     // '<Root>/Chassis_Input_Bus_enable'
    float Chassis_Input_Bus_yaw;       // '<Root>/Chassis_Input_Bus_yaw'
    float Chassis_Input_Bus_gyro_z;    // '<Root>/Chassis_Input_Bus_gyro_z'
    float Chassis_Input_Bus_twist[3];  // '<Root>/Chassis_Input_Bus_twist'
    float Chassis_Input_Bus_dm_pos[4]; // '<Root>/Chassis_Input_Bus_dm_pos'
    float Chassis_Input_Bus_dji_vel[4];// '<Root>/Chassis_Input_Bus_dji_vel'
  };

  // External outputs (root outports fed by signals with default storage)
  struct ExtY_SwerveControl_T {
    bool Chassis_Output_Bus_ready;     // '<Root>/Chassis_Output_Bus_ready'
    float Chassis_Output_Bus_dji_current[4];
                                     // '<Root>/Chassis_Output_Bus_dji_current'
    float Chassis_Output_Bus_dm_p_cmd[4];// '<Root>/Chassis_Output_Bus_dm_p_cmd' 
    float Chassis_Output_Bus_dm_v_des[4];// '<Root>/Chassis_Output_Bus_dm_v_des' 
    float Chassis_Output_Bus_dm_kp[4]; // '<Root>/Chassis_Output_Bus_dm_kp'
    float Chassis_Output_Bus_dm_kd[4]; // '<Root>/Chassis_Output_Bus_dm_kd'
  };

  // Parameters (default storage)
  struct P_SwerveControl_T {
    float u_Swerve_Kinematics_ChassisLeng;
                              // Mask Parameter: u_Swerve_Kinematics_ChassisLeng
                                 //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_ChassisWidt;
                              // Mask Parameter: u_Swerve_Kinematics_ChassisWidt
                                 //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_DriveAccele;
                              // Mask Parameter: u_Swerve_Kinematics_DriveAccele
                                 //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_DriveMaxSpe;
                              // Mask Parameter: u_Swerve_Kinematics_DriveMaxSpe
                                 //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_GearRatio;
                                // Mask Parameter: u_Swerve_Kinematics_GearRatio
                                   //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_HomeDwellTi;
                              // Mask Parameter: u_Swerve_Kinematics_HomeDwellTi
                                 //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_HomeRate;
                                 // Mask Parameter: u_Swerve_Kinematics_HomeRate
                                    //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_HomeToleran;
                              // Mask Parameter: u_Swerve_Kinematics_HomeToleran
                                 //  Referenced by: '<S3>/Swerve Control'

    float DiscreteDerivative_ICPrevScaled;
                              // Mask Parameter: DiscreteDerivative_ICPrevScaled
                                 //  Referenced by: '<S66>/UD'

    float PIDController_LowerSaturationLi;
                              // Mask Parameter: PIDController_LowerSaturationLi
                                 //  Referenced by: '<S48>/Saturation'

    float PIDController_P;             // Mask Parameter: PIDController_P
                                          //  Referenced by: '<S46>/Proportional Gain'

    float u_Swerve_Kinematics_SteerFFGain;
                              // Mask Parameter: u_Swerve_Kinematics_SteerFFGain
                                 //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_SteerKd;
                                  // Mask Parameter: u_Swerve_Kinematics_SteerKd
                                     //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_SteerKp;
                                  // Mask Parameter: u_Swerve_Kinematics_SteerKp
                                     //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_SteerRate;
                                // Mask Parameter: u_Swerve_Kinematics_SteerRate
                                   //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_SteeringOff[4];
                              // Mask Parameter: u_Swerve_Kinematics_SteeringOff
                                 //  Referenced by: '<S3>/Swerve Control'

    float PIDController_UpperSaturationLi;
                              // Mask Parameter: PIDController_UpperSaturationLi
                                 //  Referenced by: '<S48>/Saturation'

    float u_Swerve_Kinematics_WheelRadius;
                              // Mask Parameter: u_Swerve_Kinematics_WheelRadius
                                 //  Referenced by: '<S3>/Swerve Control'

    double Constant2_Value;            // Expression: 30
                                          //  Referenced by: '<S65>/Constant2'

    double Constant3_Value;            // Expression: 0.1
                                          //  Referenced by: '<S65>/Constant3'

    double Constant1_Value[4];         // Expression: [1080; 1080; 1080;1080]
                                          //  Referenced by: '<S65>/Constant1'

    float Constant_Value;              // Computed Parameter: Constant_Value
                                          //  Referenced by: '<S2>/Constant'

    float DJI_Current_Y0;              // Computed Parameter: DJI_Current_Y0
                                          //  Referenced by: '<S1>/DJI_Current'

    float raw_command_Y0;              // Computed Parameter: raw_command_Y0
                                          //  Referenced by: '<S1>/raw_command'

    float steer_ff_Y0;                 // Computed Parameter: steer_ff_Y0
                                          //  Referenced by: '<S1>/steer_ff'

    float dm_kp_Y0;                    // Computed Parameter: dm_kp_Y0
                                          //  Referenced by: '<S1>/dm_kp'

    float dm_kd_Y0;                    // Computed Parameter: dm_kd_Y0
                                          //  Referenced by: '<S1>/dm_kd'

    float UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S74>/Unit Delay'

    float Gain_Gain[2];                // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S74>/Gain'

    float Gain1_Gain[2];               // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S74>/Gain1'

    float UnitDelay_InitialCondition_o;
                             // Computed Parameter: UnitDelay_InitialCondition_o
                                //  Referenced by: '<S85>/Unit Delay'

    float Gain_Gain_e[2];              // Computed Parameter: Gain_Gain_e
                                          //  Referenced by: '<S85>/Gain'

    float Gain1_Gain_a[2];             // Computed Parameter: Gain1_Gain_a
                                          //  Referenced by: '<S85>/Gain1'

    float UnitDelay_InitialCondition_e;
                             // Computed Parameter: UnitDelay_InitialCondition_e
                                //  Referenced by: '<S96>/Unit Delay'

    float Gain_Gain_o[2];              // Computed Parameter: Gain_Gain_o
                                          //  Referenced by: '<S96>/Gain'

    float Gain1_Gain_k[2];             // Computed Parameter: Gain1_Gain_k
                                          //  Referenced by: '<S96>/Gain1'

    float UnitDelay_InitialCondition_l;
                             // Computed Parameter: UnitDelay_InitialCondition_l
                                //  Referenced by: '<S107>/Unit Delay'

    float Gain_Gain_c[2];              // Computed Parameter: Gain_Gain_c
                                          //  Referenced by: '<S107>/Gain'

    float Gain1_Gain_aw[2];            // Computed Parameter: Gain1_Gain_aw
                                          //  Referenced by: '<S107>/Gain1'

    float DeadZone_Start;              // Computed Parameter: DeadZone_Start
                                          //  Referenced by: '<S2>/Dead Zone'

    float DeadZone_End;                // Computed Parameter: DeadZone_End
                                          //  Referenced by: '<S2>/Dead Zone'

    float TSamp_WtEt;                  // Computed Parameter: TSamp_WtEt
                                          //  Referenced by: '<S66>/TSamp'

    float DiscreteFilter_NumCoef;  // Computed Parameter: DiscreteFilter_NumCoef
                                      //  Referenced by: '<S60>/Discrete Filter'

    float DiscreteFilter_DenCoef[2];
                                   // Computed Parameter: DiscreteFilter_DenCoef
                                      //  Referenced by: '<S60>/Discrete Filter'

    float DiscreteFilter_InitialStates;
                             // Computed Parameter: DiscreteFilter_InitialStates
                                //  Referenced by: '<S60>/Discrete Filter'

    float Gain_Gain_c5;                // Computed Parameter: Gain_Gain_c5
                                          //  Referenced by: '<S60>/Gain'

    float Gain4_Gain[2];               // Computed Parameter: Gain4_Gain
                                          //  Referenced by: '<S107>/Gain4'

    float Delay_InitialCondition;  // Computed Parameter: Delay_InitialCondition
                                      //  Referenced by: '<S100>/Delay'

    float Gain3_Gain[2];               // Computed Parameter: Gain3_Gain
                                          //  Referenced by: '<S107>/Gain3'

    float Gain2_Gain[4];               // Computed Parameter: Gain2_Gain
                                          //  Referenced by: '<S107>/Gain2'

    float Gain4_Gain_g[2];             // Computed Parameter: Gain4_Gain_g
                                          //  Referenced by: '<S96>/Gain4'

    float Delay_InitialCondition_m;
                                 // Computed Parameter: Delay_InitialCondition_m
                                    //  Referenced by: '<S89>/Delay'

    float Gain3_Gain_o[2];             // Computed Parameter: Gain3_Gain_o
                                          //  Referenced by: '<S96>/Gain3'

    float Gain2_Gain_b[4];             // Computed Parameter: Gain2_Gain_b
                                          //  Referenced by: '<S96>/Gain2'

    float Gain4_Gain_c[2];             // Computed Parameter: Gain4_Gain_c
                                          //  Referenced by: '<S85>/Gain4'

    float Delay_InitialCondition_j;
                                 // Computed Parameter: Delay_InitialCondition_j
                                    //  Referenced by: '<S78>/Delay'

    float Gain3_Gain_p[2];             // Computed Parameter: Gain3_Gain_p
                                          //  Referenced by: '<S85>/Gain3'

    float Gain2_Gain_g[4];             // Computed Parameter: Gain2_Gain_g
                                          //  Referenced by: '<S85>/Gain2'

    float Gain4_Gain_d[2];             // Computed Parameter: Gain4_Gain_d
                                          //  Referenced by: '<S74>/Gain4'

    float Delay_InitialCondition_d;
                                 // Computed Parameter: Delay_InitialCondition_d
                                    //  Referenced by: '<S67>/Delay'

    float Gain3_Gain_i[2];             // Computed Parameter: Gain3_Gain_i
                                          //  Referenced by: '<S74>/Gain3'

    float Gain2_Gain_h[4];             // Computed Parameter: Gain2_Gain_h
                                          //  Referenced by: '<S74>/Gain2'

    float Gain_Gain_h;                 // Computed Parameter: Gain_Gain_h
                                          //  Referenced by: '<S73>/Gain'

    float Gain1_Gain_b;                // Computed Parameter: Gain1_Gain_b
                                          //  Referenced by: '<S73>/Gain1'

    float Saturation_UpperSat;        // Computed Parameter: Saturation_UpperSat
                                         //  Referenced by: '<S75>/Saturation'

    float Saturation_LowerSat;        // Computed Parameter: Saturation_LowerSat
                                         //  Referenced by: '<S75>/Saturation'

    float Gain_Gain_e0;                // Computed Parameter: Gain_Gain_e0
                                          //  Referenced by: '<S84>/Gain'

    float Gain1_Gain_kq;               // Computed Parameter: Gain1_Gain_kq
                                          //  Referenced by: '<S84>/Gain1'

    float Saturation_UpperSat_h;    // Computed Parameter: Saturation_UpperSat_h
                                       //  Referenced by: '<S86>/Saturation'

    float Saturation_LowerSat_n;    // Computed Parameter: Saturation_LowerSat_n
                                       //  Referenced by: '<S86>/Saturation'

    float Gain_Gain_i;                 // Computed Parameter: Gain_Gain_i
                                          //  Referenced by: '<S95>/Gain'

    float Gain1_Gain_g;                // Computed Parameter: Gain1_Gain_g
                                          //  Referenced by: '<S95>/Gain1'

    float Saturation_UpperSat_n;    // Computed Parameter: Saturation_UpperSat_n
                                       //  Referenced by: '<S97>/Saturation'

    float Saturation_LowerSat_m;    // Computed Parameter: Saturation_LowerSat_m
                                       //  Referenced by: '<S97>/Saturation'

    float Gain_Gain_n;                 // Computed Parameter: Gain_Gain_n
                                          //  Referenced by: '<S106>/Gain'

    float Gain1_Gain_e;                // Computed Parameter: Gain1_Gain_e
                                          //  Referenced by: '<S106>/Gain1'

    float Saturation_UpperSat_o;    // Computed Parameter: Saturation_UpperSat_o
                                       //  Referenced by: '<S108>/Saturation'

    float Saturation_LowerSat_ny;  // Computed Parameter: Saturation_LowerSat_ny
                                      //  Referenced by: '<S108>/Saturation'

    float Gain_Gain_eq;                // Computed Parameter: Gain_Gain_eq
                                          //  Referenced by: '<Root>/Gain'

    float Gain1_Gain_h;                // Computed Parameter: Gain1_Gain_h
                                          //  Referenced by: '<Root>/Gain1'

    bool ready_Y0;                     // Computed Parameter: ready_Y0
                                          //  Referenced by: '<S1>/ready'

  };

  // Real-time Model Data Structure
  struct RT_MODEL_SwerveControl_T {
    RTWExtModeInfo *extModeInfo;

    //
    //  Sizes:
    //  The following substructure contains sizes information
    //  for many of the model attributes such as inputs, outputs,
    //  dwork, sample times, etc.

    struct {
      uint32_t checksums[4];
    } Sizes;

    //
    //  SpecialInfo:
    //  The following substructure contains special information
    //  related to other components that are dependent on RTW.

    struct {
      const void *mappingInfo;
    } SpecialInfo;

    //
    //  Timing:
    //  The following substructure contains information regarding
    //  the timing information for the model.

    struct {
      double taskTime0;
      uint32_t clockTick0;
      double stepSize0;
      double tFinal;
      bool stopRequestedFlag;
    } Timing;
  };

  // Copy Constructor
  SwerveController(SwerveController const&) = delete;

  // Assignment Operator
  SwerveController& operator= (SwerveController const&) & = delete;

  // Move Constructor
  SwerveController(SwerveController &&) = delete;

  // Move Assignment Operator
  SwerveController& operator= (SwerveController &&) = delete;

  // Real-Time Model get method
  SwerveController::RT_MODEL_SwerveControl_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_SwerveControl_T *pExtU_SwerveControl_T)
  {
    SwerveControl_U = *pExtU_SwerveControl_T;
  }

  // Root outports get method
  const ExtY_SwerveControl_T &getExternalOutputs() const
  {
    return SwerveControl_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  static void terminate();

  // Constructor
  SwerveController();

  // Destructor
  ~SwerveController();

  // private data and function members
 private:
  // External inputs
  ExtU_SwerveControl_T SwerveControl_U;

  // External outputs
  ExtY_SwerveControl_T SwerveControl_Y;

  // Block signals
  B_SwerveControl_T SwerveControl_B;

  // Block states
  DW_SwerveControl_T SwerveControl_DW;

  // Tunable parameters
  static P_SwerveControl_T SwerveControl_P;

  // Real-Time Model
  RT_MODEL_SwerveControl_T SwerveControl_M;
};

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S66>/Data Type Duplicate' : Unused code path elimination
//  Block '<S76>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S77>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S87>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S88>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S98>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S99>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S109>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S110>/Zero-Order Hold' : Eliminated since input and output rates are identical


//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'SwerveControl'
//  '<S1>'   : 'SwerveControl/Chassis_Control_Enabled'
//  '<S2>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control'
//  '<S3>'   : 'SwerveControl/Chassis_Control_Enabled/2_Swerve_Kinematics'
//  '<S4>'   : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control'
//  '<S5>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/Heading_StateMachine'
//  '<S6>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller'
//  '<S7>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Anti-windup'
//  '<S8>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/D Gain'
//  '<S9>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/External Derivative'
//  '<S10>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter'
//  '<S11>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter ICs'
//  '<S12>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/I Gain'
//  '<S13>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain'
//  '<S14>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain Fdbk'
//  '<S15>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator'
//  '<S16>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator ICs'
//  '<S17>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Copy'
//  '<S18>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Gain'
//  '<S19>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/P Copy'
//  '<S20>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Parallel P Gain'
//  '<S21>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Reset Signal'
//  '<S22>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation'
//  '<S23>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation Fdbk'
//  '<S24>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum'
//  '<S25>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum Fdbk'
//  '<S26>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode'
//  '<S27>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode Sum'
//  '<S28>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Integral'
//  '<S29>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Ngain'
//  '<S30>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/postSat Signal'
//  '<S31>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preInt Signal'
//  '<S32>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preSat Signal'
//  '<S33>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Anti-windup/Disabled'
//  '<S34>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/D Gain/Disabled'
//  '<S35>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/External Derivative/Disabled'
//  '<S36>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter/Disabled'
//  '<S37>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter ICs/Disabled'
//  '<S38>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/I Gain/Disabled'
//  '<S39>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain/Passthrough'
//  '<S40>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain Fdbk/Disabled'
//  '<S41>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator/Disabled'
//  '<S42>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator ICs/Disabled'
//  '<S43>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Copy/Disabled wSignal Specification'
//  '<S44>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Gain/Disabled'
//  '<S45>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/P Copy/Disabled'
//  '<S46>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Parallel P Gain/Internal Parameters'
//  '<S47>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Reset Signal/Disabled'
//  '<S48>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation/Enabled'
//  '<S49>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation Fdbk/Disabled'
//  '<S50>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum/Passthrough_P'
//  '<S51>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum Fdbk/Disabled'
//  '<S52>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode/Disabled'
//  '<S53>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode Sum/Passthrough'
//  '<S54>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Integral/TsSignalSpecification'
//  '<S55>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Ngain/Passthrough'
//  '<S56>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/postSat Signal/Forward_Path'
//  '<S57>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preInt Signal/Internal PreInt'
//  '<S58>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preSat Signal/Forward_Path'
//  '<S59>'  : 'SwerveControl/Chassis_Control_Enabled/2_Swerve_Kinematics/Swerve Control'
//  '<S60>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Accel_Feedforward'
//  '<S61>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1'
//  '<S62>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2'
//  '<S63>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3'
//  '<S64>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4'
//  '<S65>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Wheel_Sync_Current'
//  '<S66>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Accel_Feedforward/Discrete Derivative'
//  '<S67>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC'
//  '<S68>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/error feedback'
//  '<S69>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/extended state observer'
//  '<S70>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/input saturation'
//  '<S71>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/rZOH'
//  '<S72>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/yZOH'
//  '<S73>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/error feedback/first order'
//  '<S74>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/extended state observer/discrete time'
//  '<S75>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/input saturation/enabled'
//  '<S76>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/rZOH/enabled'
//  '<S77>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/yZOH/enabled'
//  '<S78>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC'
//  '<S79>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/error feedback'
//  '<S80>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/extended state observer'
//  '<S81>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/input saturation'
//  '<S82>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/rZOH'
//  '<S83>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/yZOH'
//  '<S84>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/error feedback/first order'
//  '<S85>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/extended state observer/discrete time'
//  '<S86>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/input saturation/enabled'
//  '<S87>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/rZOH/enabled'
//  '<S88>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/yZOH/enabled'
//  '<S89>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC'
//  '<S90>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/error feedback'
//  '<S91>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/extended state observer'
//  '<S92>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/input saturation'
//  '<S93>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/rZOH'
//  '<S94>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/yZOH'
//  '<S95>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/error feedback/first order'
//  '<S96>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/extended state observer/discrete time'
//  '<S97>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/input saturation/enabled'
//  '<S98>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/rZOH/enabled'
//  '<S99>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/yZOH/enabled'
//  '<S100>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC'
//  '<S101>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/error feedback'
//  '<S102>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/extended state observer'
//  '<S103>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/input saturation'
//  '<S104>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/rZOH'
//  '<S105>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/yZOH'
//  '<S106>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/error feedback/first order'
//  '<S107>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/extended state observer/discrete time'
//  '<S108>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/input saturation/enabled'
//  '<S109>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/rZOH/enabled'
//  '<S110>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/yZOH/enabled'
//  '<S111>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Wheel_Sync_Current/Sync_Current_Calc'

#endif                                 // SwerveControl_h_

//
// File trailer for generated code.
//
// [EOF]
//
