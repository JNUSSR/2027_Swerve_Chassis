//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.h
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
    float xhat[2];                     // '<S18>/Add'
    float xhat_h[2];                   // '<S29>/Add'
    float xhat_b[2];                   // '<S40>/Add'
    float xhat_l[2];                   // '<S51>/Add'
    float TmpSignalConversionAtTAQSigLogg[8];
    // '<S1>/TmpSignal ConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_0Inport1' 
    float DiscreteFilter[4];           // '<S1>/Discrete Filter'
    float Saturation;                  // '<S19>/Saturation'
    float Saturation_p;                // '<S30>/Saturation'
    float Saturation_e;                // '<S41>/Saturation'
    float Saturation_f;                // '<S52>/Saturation'
    float Constant4;                   // '<S1>/Constant4'
    float OutportBufferFordm_kp[4];    // '<S1>/OutportBufferFordm_kp'
    float Constant5;                   // '<S1>/Constant5'
    float OutportBufferFordm_kd[4];    // '<S1>/OutportBufferFordm_kd'
    float raw_command[4];              // '<S1>/Swerve Control'
    float steer_ff[4];                 // '<S1>/Swerve Control'
    float theta_actual[4];
    float TSamp[4];                    // '<S6>/TSamp'
    float target_yaw;                  // '<S1>/MATLAB Function1'
    float vx;
    float vy;
    float speed;
    float error;
    float continuity_cost;
    float candidate;
    float distance;
    float best_continuity;
    float cost;
    float continuity;
    int32_t continuing_k;
    bool ready;                        // '<S1>/Swerve Control'
  };

  // Block states (default storage) for system '<Root>'
  struct DW_SwerveControl_T {
    struct {
      void *LoggedData[2];
    } Scope_PWORK;                     // '<Root>/Scope'

    struct {
      void *LoggedData;
    } Scope_PWORK_b;                   // '<S1>/Scope'

    struct {
      void *LoggedData;
    } Scope7_PWORK;                    // '<S1>/Scope7'

    struct {
      void *LoggedData;
    } Scope9_PWORK;                    // '<S1>/Scope9'

    struct {
      void *LoggedData[2];
    } Scope2_PWORK;                    // '<S1>/Scope2'

    struct {
      void *LoggedData[4];
    } Scope1_PWORK;                    // '<S1>/Scope1'

    struct {
      void *LoggedData[4];
    } Scope5_PWORK;                    // '<S1>/Scope5'

    float UnitDelay_DSTATE[2];         // '<S18>/Unit Delay'
    float UnitDelay_DSTATE_p[2];       // '<S29>/Unit Delay'
    float UnitDelay_DSTATE_m[2];       // '<S40>/Unit Delay'
    float UnitDelay_DSTATE_mk[2];      // '<S51>/Unit Delay'
    float UD_DSTATE[4];                // '<S6>/UD'
    float DiscreteFilter_states[4];    // '<S1>/Discrete Filter'
    float Delay_DSTATE[2];             // '<S44>/Delay'
    float Delay_DSTATE_l[2];           // '<S33>/Delay'
    float Delay_DSTATE_g[2];           // '<S22>/Delay'
    float Delay_DSTATE_b[2];           // '<S11>/Delay'
    float position[4];                 // '<S1>/Swerve Control'
    float target[4];                   // '<S1>/Swerve Control'
    float drive[4];                    // '<S1>/Swerve Control'
    float yaw_latch;                   // '<S1>/MATLAB Function1'
    uint32_t dwell;                    // '<S1>/Swerve Control'
    uint16_t settle_ticks;             // '<S1>/MATLAB Function1'
    int8_t Subsystem_SubsysRanBC;      // '<Root>/Subsystem'
    bool position_not_empty;           // '<S1>/Swerve Control'
    bool holding[4];                   // '<S1>/Swerve Control'
    bool homed;                        // '<S1>/Swerve Control'
    bool yaw_latch_not_empty;          // '<S1>/MATLAB Function1'
    bool Subsystem_MODE;               // '<Root>/Subsystem'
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
    float DiscreteDerivative_ICPrevScaled;
                              // Mask Parameter: DiscreteDerivative_ICPrevScaled
                                 //  Referenced by: '<S6>/UD'

    float PIDController_LowerSaturationLi;
                              // Mask Parameter: PIDController_LowerSaturationLi
                                 //  Referenced by: '<S96>/Saturation'

    float PIDController_P;             // Mask Parameter: PIDController_P
                                          //  Referenced by: '<S94>/Proportional Gain'

    float PIDController_UpperSaturationLi;
                              // Mask Parameter: PIDController_UpperSaturationLi
                                 //  Referenced by: '<S96>/Saturation'

    double Constant2_Value;            // Expression: 30
                                          //  Referenced by: '<S1>/Constant2'

    double Constant3_Value;            // Expression: 0.1
                                          //  Referenced by: '<S1>/Constant3'

    double Constant1_Value[4];         // Expression: [1080; 1080; 1080;1080]
                                          //  Referenced by: '<S1>/Constant1'

    float Constant_Value;              // Computed Parameter: Constant_Value
                                          //  Referenced by: '<S1>/Constant'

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
                                  //  Referenced by: '<S18>/Unit Delay'

    float Gain_Gain[2];                // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S18>/Gain'

    float Gain1_Gain[2];               // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S18>/Gain1'

    float UnitDelay_InitialCondition_o;
                             // Computed Parameter: UnitDelay_InitialCondition_o
                                //  Referenced by: '<S29>/Unit Delay'

    float Gain_Gain_e[2];              // Computed Parameter: Gain_Gain_e
                                          //  Referenced by: '<S29>/Gain'

    float Gain1_Gain_a[2];             // Computed Parameter: Gain1_Gain_a
                                          //  Referenced by: '<S29>/Gain1'

    float UnitDelay_InitialCondition_e;
                             // Computed Parameter: UnitDelay_InitialCondition_e
                                //  Referenced by: '<S40>/Unit Delay'

    float Gain_Gain_o[2];              // Computed Parameter: Gain_Gain_o
                                          //  Referenced by: '<S40>/Gain'

    float Gain1_Gain_k[2];             // Computed Parameter: Gain1_Gain_k
                                          //  Referenced by: '<S40>/Gain1'

    float UnitDelay_InitialCondition_l;
                             // Computed Parameter: UnitDelay_InitialCondition_l
                                //  Referenced by: '<S51>/Unit Delay'

    float Gain_Gain_c[2];              // Computed Parameter: Gain_Gain_c
                                          //  Referenced by: '<S51>/Gain'

    float Gain1_Gain_aw[2];            // Computed Parameter: Gain1_Gain_aw
                                          //  Referenced by: '<S51>/Gain1'

    float DeadZone_Start;              // Computed Parameter: DeadZone_Start
                                          //  Referenced by: '<S1>/Dead Zone'

    float DeadZone_End;                // Computed Parameter: DeadZone_End
                                          //  Referenced by: '<S1>/Dead Zone'

    float SteeringOffset_Value[4];     // Expression: swerve_control_offset()
                                          //  Referenced by: '<S1>/Steering Offset'

    float TSamp_WtEt;                  // Computed Parameter: TSamp_WtEt
                                          //  Referenced by: '<S6>/TSamp'

    float DiscreteFilter_NumCoef;  // Computed Parameter: DiscreteFilter_NumCoef
                                      //  Referenced by: '<S1>/Discrete Filter'

    float DiscreteFilter_DenCoef[2];
                                   // Computed Parameter: DiscreteFilter_DenCoef
                                      //  Referenced by: '<S1>/Discrete Filter'

    float DiscreteFilter_InitialStates;
                             // Computed Parameter: DiscreteFilter_InitialStates
                                //  Referenced by: '<S1>/Discrete Filter'

    float Gain_Gain_c5;                // Computed Parameter: Gain_Gain_c5
                                          //  Referenced by: '<S1>/Gain'

    float Gain4_Gain[2];               // Computed Parameter: Gain4_Gain
                                          //  Referenced by: '<S51>/Gain4'

    float Delay_InitialCondition;  // Computed Parameter: Delay_InitialCondition
                                      //  Referenced by: '<S44>/Delay'

    float Gain3_Gain[2];               // Computed Parameter: Gain3_Gain
                                          //  Referenced by: '<S51>/Gain3'

    float Gain2_Gain[4];               // Computed Parameter: Gain2_Gain
                                          //  Referenced by: '<S51>/Gain2'

    float Gain4_Gain_g[2];             // Computed Parameter: Gain4_Gain_g
                                          //  Referenced by: '<S40>/Gain4'

    float Delay_InitialCondition_m;
                                 // Computed Parameter: Delay_InitialCondition_m
                                    //  Referenced by: '<S33>/Delay'

    float Gain3_Gain_o[2];             // Computed Parameter: Gain3_Gain_o
                                          //  Referenced by: '<S40>/Gain3'

    float Gain2_Gain_b[4];             // Computed Parameter: Gain2_Gain_b
                                          //  Referenced by: '<S40>/Gain2'

    float Gain4_Gain_c[2];             // Computed Parameter: Gain4_Gain_c
                                          //  Referenced by: '<S29>/Gain4'

    float Delay_InitialCondition_j;
                                 // Computed Parameter: Delay_InitialCondition_j
                                    //  Referenced by: '<S22>/Delay'

    float Gain3_Gain_p[2];             // Computed Parameter: Gain3_Gain_p
                                          //  Referenced by: '<S29>/Gain3'

    float Gain2_Gain_g[4];             // Computed Parameter: Gain2_Gain_g
                                          //  Referenced by: '<S29>/Gain2'

    float Gain4_Gain_d[2];             // Computed Parameter: Gain4_Gain_d
                                          //  Referenced by: '<S18>/Gain4'

    float Delay_InitialCondition_d;
                                 // Computed Parameter: Delay_InitialCondition_d
                                    //  Referenced by: '<S11>/Delay'

    float Gain3_Gain_i[2];             // Computed Parameter: Gain3_Gain_i
                                          //  Referenced by: '<S18>/Gain3'

    float Gain2_Gain_h[4];             // Computed Parameter: Gain2_Gain_h
                                          //  Referenced by: '<S18>/Gain2'

    float Gain_Gain_h;                 // Computed Parameter: Gain_Gain_h
                                          //  Referenced by: '<S17>/Gain'

    float Gain1_Gain_b;                // Computed Parameter: Gain1_Gain_b
                                          //  Referenced by: '<S17>/Gain1'

    float Saturation_UpperSat;        // Computed Parameter: Saturation_UpperSat
                                         //  Referenced by: '<S19>/Saturation'

    float Saturation_LowerSat;        // Computed Parameter: Saturation_LowerSat
                                         //  Referenced by: '<S19>/Saturation'

    float Gain_Gain_e0;                // Computed Parameter: Gain_Gain_e0
                                          //  Referenced by: '<S28>/Gain'

    float Gain1_Gain_kq;               // Computed Parameter: Gain1_Gain_kq
                                          //  Referenced by: '<S28>/Gain1'

    float Saturation_UpperSat_h;    // Computed Parameter: Saturation_UpperSat_h
                                       //  Referenced by: '<S30>/Saturation'

    float Saturation_LowerSat_n;    // Computed Parameter: Saturation_LowerSat_n
                                       //  Referenced by: '<S30>/Saturation'

    float Gain_Gain_i;                 // Computed Parameter: Gain_Gain_i
                                          //  Referenced by: '<S39>/Gain'

    float Gain1_Gain_g;                // Computed Parameter: Gain1_Gain_g
                                          //  Referenced by: '<S39>/Gain1'

    float Saturation_UpperSat_n;    // Computed Parameter: Saturation_UpperSat_n
                                       //  Referenced by: '<S41>/Saturation'

    float Saturation_LowerSat_m;    // Computed Parameter: Saturation_LowerSat_m
                                       //  Referenced by: '<S41>/Saturation'

    float Gain_Gain_n;                 // Computed Parameter: Gain_Gain_n
                                          //  Referenced by: '<S50>/Gain'

    float Gain1_Gain_e;                // Computed Parameter: Gain1_Gain_e
                                          //  Referenced by: '<S50>/Gain1'

    float Saturation_UpperSat_o;    // Computed Parameter: Saturation_UpperSat_o
                                       //  Referenced by: '<S52>/Saturation'

    float Saturation_LowerSat_ny;  // Computed Parameter: Saturation_LowerSat_ny
                                      //  Referenced by: '<S52>/Saturation'

    float Constant4_Value;             // Computed Parameter: Constant4_Value
                                          //  Referenced by: '<S1>/Constant4'

    float Constant5_Value;             // Computed Parameter: Constant5_Value
                                          //  Referenced by: '<S1>/Constant5'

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
//  Block '<S6>/Data Type Duplicate' : Unused code path elimination
//  Block '<S20>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S21>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S31>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S32>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S42>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S43>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S53>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S54>/Zero-Order Hold' : Eliminated since input and output rates are identical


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
//  '<S1>'   : 'SwerveControl/Subsystem'
//  '<S2>'   : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1'
//  '<S3>'   : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2'
//  '<S4>'   : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3'
//  '<S5>'   : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4'
//  '<S6>'   : 'SwerveControl/Subsystem/Discrete Derivative'
//  '<S7>'   : 'SwerveControl/Subsystem/MATLAB Function'
//  '<S8>'   : 'SwerveControl/Subsystem/MATLAB Function1'
//  '<S9>'   : 'SwerveControl/Subsystem/PID Controller'
//  '<S10>'  : 'SwerveControl/Subsystem/Swerve Control'
//  '<S11>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC'
//  '<S12>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/error feedback'
//  '<S13>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/extended state observer'
//  '<S14>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/input saturation'
//  '<S15>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/rZOH'
//  '<S16>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/yZOH'
//  '<S17>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/error feedback/first order'
//  '<S18>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/extended state observer/discrete time'
//  '<S19>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/input saturation/enabled'
//  '<S20>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/rZOH/enabled'
//  '<S21>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control1/ADRC/yZOH/enabled'
//  '<S22>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC'
//  '<S23>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/error feedback'
//  '<S24>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/extended state observer'
//  '<S25>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/input saturation'
//  '<S26>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/rZOH'
//  '<S27>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/yZOH'
//  '<S28>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/error feedback/first order'
//  '<S29>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/extended state observer/discrete time'
//  '<S30>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/input saturation/enabled'
//  '<S31>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/rZOH/enabled'
//  '<S32>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control2/ADRC/yZOH/enabled'
//  '<S33>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC'
//  '<S34>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/error feedback'
//  '<S35>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/extended state observer'
//  '<S36>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/input saturation'
//  '<S37>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/rZOH'
//  '<S38>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/yZOH'
//  '<S39>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/error feedback/first order'
//  '<S40>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/extended state observer/discrete time'
//  '<S41>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/input saturation/enabled'
//  '<S42>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/rZOH/enabled'
//  '<S43>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control3/ADRC/yZOH/enabled'
//  '<S44>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC'
//  '<S45>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/error feedback'
//  '<S46>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/extended state observer'
//  '<S47>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/input saturation'
//  '<S48>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/rZOH'
//  '<S49>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/yZOH'
//  '<S50>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/error feedback/first order'
//  '<S51>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/extended state observer/discrete time'
//  '<S52>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/input saturation/enabled'
//  '<S53>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/rZOH/enabled'
//  '<S54>'  : 'SwerveControl/Subsystem/Active Disturbance Rejection Control4/ADRC/yZOH/enabled'
//  '<S55>'  : 'SwerveControl/Subsystem/PID Controller/Anti-windup'
//  '<S56>'  : 'SwerveControl/Subsystem/PID Controller/D Gain'
//  '<S57>'  : 'SwerveControl/Subsystem/PID Controller/External Derivative'
//  '<S58>'  : 'SwerveControl/Subsystem/PID Controller/Filter'
//  '<S59>'  : 'SwerveControl/Subsystem/PID Controller/Filter ICs'
//  '<S60>'  : 'SwerveControl/Subsystem/PID Controller/I Gain'
//  '<S61>'  : 'SwerveControl/Subsystem/PID Controller/Ideal P Gain'
//  '<S62>'  : 'SwerveControl/Subsystem/PID Controller/Ideal P Gain Fdbk'
//  '<S63>'  : 'SwerveControl/Subsystem/PID Controller/Integrator'
//  '<S64>'  : 'SwerveControl/Subsystem/PID Controller/Integrator ICs'
//  '<S65>'  : 'SwerveControl/Subsystem/PID Controller/N Copy'
//  '<S66>'  : 'SwerveControl/Subsystem/PID Controller/N Gain'
//  '<S67>'  : 'SwerveControl/Subsystem/PID Controller/P Copy'
//  '<S68>'  : 'SwerveControl/Subsystem/PID Controller/Parallel P Gain'
//  '<S69>'  : 'SwerveControl/Subsystem/PID Controller/Reset Signal'
//  '<S70>'  : 'SwerveControl/Subsystem/PID Controller/Saturation'
//  '<S71>'  : 'SwerveControl/Subsystem/PID Controller/Saturation Fdbk'
//  '<S72>'  : 'SwerveControl/Subsystem/PID Controller/Sum'
//  '<S73>'  : 'SwerveControl/Subsystem/PID Controller/Sum Fdbk'
//  '<S74>'  : 'SwerveControl/Subsystem/PID Controller/Tracking Mode'
//  '<S75>'  : 'SwerveControl/Subsystem/PID Controller/Tracking Mode Sum'
//  '<S76>'  : 'SwerveControl/Subsystem/PID Controller/Tsamp - Integral'
//  '<S77>'  : 'SwerveControl/Subsystem/PID Controller/Tsamp - Ngain'
//  '<S78>'  : 'SwerveControl/Subsystem/PID Controller/postSat Signal'
//  '<S79>'  : 'SwerveControl/Subsystem/PID Controller/preInt Signal'
//  '<S80>'  : 'SwerveControl/Subsystem/PID Controller/preSat Signal'
//  '<S81>'  : 'SwerveControl/Subsystem/PID Controller/Anti-windup/Disabled'
//  '<S82>'  : 'SwerveControl/Subsystem/PID Controller/D Gain/Disabled'
//  '<S83>'  : 'SwerveControl/Subsystem/PID Controller/External Derivative/Disabled'
//  '<S84>'  : 'SwerveControl/Subsystem/PID Controller/Filter/Disabled'
//  '<S85>'  : 'SwerveControl/Subsystem/PID Controller/Filter ICs/Disabled'
//  '<S86>'  : 'SwerveControl/Subsystem/PID Controller/I Gain/Disabled'
//  '<S87>'  : 'SwerveControl/Subsystem/PID Controller/Ideal P Gain/Passthrough'
//  '<S88>'  : 'SwerveControl/Subsystem/PID Controller/Ideal P Gain Fdbk/Disabled'
//  '<S89>'  : 'SwerveControl/Subsystem/PID Controller/Integrator/Disabled'
//  '<S90>'  : 'SwerveControl/Subsystem/PID Controller/Integrator ICs/Disabled'
//  '<S91>'  : 'SwerveControl/Subsystem/PID Controller/N Copy/Disabled wSignal Specification'
//  '<S92>'  : 'SwerveControl/Subsystem/PID Controller/N Gain/Disabled'
//  '<S93>'  : 'SwerveControl/Subsystem/PID Controller/P Copy/Disabled'
//  '<S94>'  : 'SwerveControl/Subsystem/PID Controller/Parallel P Gain/Internal Parameters'
//  '<S95>'  : 'SwerveControl/Subsystem/PID Controller/Reset Signal/Disabled'
//  '<S96>'  : 'SwerveControl/Subsystem/PID Controller/Saturation/Enabled'
//  '<S97>'  : 'SwerveControl/Subsystem/PID Controller/Saturation Fdbk/Disabled'
//  '<S98>'  : 'SwerveControl/Subsystem/PID Controller/Sum/Passthrough_P'
//  '<S99>'  : 'SwerveControl/Subsystem/PID Controller/Sum Fdbk/Disabled'
//  '<S100>' : 'SwerveControl/Subsystem/PID Controller/Tracking Mode/Disabled'
//  '<S101>' : 'SwerveControl/Subsystem/PID Controller/Tracking Mode Sum/Passthrough'
//  '<S102>' : 'SwerveControl/Subsystem/PID Controller/Tsamp - Integral/TsSignalSpecification'
//  '<S103>' : 'SwerveControl/Subsystem/PID Controller/Tsamp - Ngain/Passthrough'
//  '<S104>' : 'SwerveControl/Subsystem/PID Controller/postSat Signal/Forward_Path'
//  '<S105>' : 'SwerveControl/Subsystem/PID Controller/preInt Signal/Internal PreInt'
//  '<S106>' : 'SwerveControl/Subsystem/PID Controller/preSat Signal/Forward_Path'

#endif                                 // SwerveControl_h_

//
// File trailer for generated code.
//
// [EOF]
//
