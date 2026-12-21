//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl.h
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
    float steer_ff[4];                 // '<S3>/Swerve Control'
    float dm_kp[4];                    // '<S3>/Swerve Control'
    float dm_kd[4];                    // '<S3>/Swerve Control'
    float x[4];
    float y[4];
    float theta_actual[4];
    float Gain;                        // '<Root>/Gain'
    float Gain1;                       // '<Root>/Gain1'
    float xhat[2];                     // '<S76>/Add'
    float xhat_h[2];                   // '<S87>/Add'
    float xhat_b[2];                   // '<S98>/Add'
    float xhat_l[2];                   // '<S109>/Add'
    float TmpSignalConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_[8];
    // '<S4>/TmpSignal ConversionAtTAQSigLogging_InsertedFor_Mux1_at_outport_0Inport1' 
    float DiscreteFilter[4];           // '<S62>/Discrete Filter'
    float Saturation;                  // '<S77>/Saturation'
    float Saturation_p;                // '<S88>/Saturation'
    float Saturation_e;                // '<S99>/Saturation'
    float Saturation_f;                // '<S110>/Saturation'
    float drive_ref[4];                // '<S3>/Swerve Control'
    float raw_command[4];              // '<S3>/Swerve Control'
    float target_yaw;                  // '<S2>/Heading_StateMachine'
    float angle;
    float c;
    float speed_limit;
    float fastest;
    float best_continuity;
    float cost;
    float continuity;
    int32_t k;
    int32_t b_i;
    int32_t continuing_k;
    int32_t b_step;
    int32_t c_step;
    bool x_m[4];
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
    } Scope_DriveAccelFF_PWORK;        // '<S62>/Scope_DriveAccelFF'

    struct {
      void *LoggedData[2];
    } Scope_HeadingTrack_PWORK;        // '<S2>/Scope_HeadingTrack'

    struct {
      void *LoggedData[4];
    } Scope_DriveVel_PWORK;            // '<S4>/Scope_DriveVel'

    float UnitDelay_DSTATE[2];         // '<S76>/Unit Delay'
    float UnitDelay_DSTATE_p[2];       // '<S87>/Unit Delay'
    float UnitDelay_DSTATE_m[2];       // '<S98>/Unit Delay'
    float UnitDelay_DSTATE_mk[2];      // '<S109>/Unit Delay'
    float PlannedTwist_z1_DSTATE[3];   // '<S1>/PlannedTwist_z1'
    float UD_DSTATE[4];                // '<S68>/UD'
    float DiscreteFilter_states[4];    // '<S62>/Discrete Filter'
    float Delay_DSTATE[2];             // '<S102>/Delay'
    float Delay_DSTATE_l[2];           // '<S91>/Delay'
    float Delay_DSTATE_g[2];           // '<S80>/Delay'
    float Delay_DSTATE_b[2];           // '<S69>/Delay'
    float velocity_world[2];           // '<S6>/Plan_Twist'
    float yaw_rate;                    // '<S6>/Plan_Twist'
    float yaw_ref;                     // '<S5>/Frame_StateMachine'
    float window_yaw;                  // '<S5>/Frame_StateMachine'
    float position[4];                 // '<S3>/Swerve Control'
    float target[4];                   // '<S3>/Swerve Control'
    float drive[4];                    // '<S3>/Swerve Control'
    float yaw_latch;                   // '<S2>/Heading_StateMachine'
    uint32_t dwell;                    // '<S3>/Swerve Control'
    uint16_t stable_ticks;             // '<S5>/Frame_StateMachine'
    uint16_t stable_ticks_a;           // '<S2>/Heading_StateMachine'
    bool Ready_z1_DSTATE;              // '<S1>/Ready_z1'
    int8_t Chassis_Control_Enabled_SubsysRanBC;// '<Root>/Chassis_Control_Enabled' 
    bool active;                       // '<S5>/Frame_StateMachine'
    bool active_not_empty;             // '<S5>/Frame_StateMachine'
    bool startup_wait;                 // '<S5>/Frame_StateMachine'
    bool position_not_empty;           // '<S3>/Swerve Control'
    bool holding[4];                   // '<S3>/Swerve Control'
    bool homed;                        // '<S3>/Swerve Control'
    bool yaw_latch_not_empty;          // '<S2>/Heading_StateMachine'
    bool releasing;                    // '<S2>/Heading_StateMachine'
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
    bool Chassis_Input_Bus_field_requested;
                                  // '<Root>/Chassis_Input_Bus_field_requested'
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
    float SwerveChassisLength;         // Variable: SwerveChassisLength
                                          //  Referenced by:
                                          //    '<S3>/Swerve Control'
                                          //    '<S6>/Plan_Twist'

    float SwerveChassisWidth;          // Variable: SwerveChassisWidth
                                          //  Referenced by:
                                          //    '<S3>/Swerve Control'
                                          //    '<S6>/Plan_Twist'

    float SwerveDriveMaxSpeed;         // Variable: SwerveDriveMaxSpeed
                                          //  Referenced by:
                                          //    '<S3>/Swerve Control'
                                          //    '<S6>/Plan_Twist'

    float SwerveGearRatio;             // Variable: SwerveGearRatio
                                          //  Referenced by:
                                          //    '<S3>/Swerve Control'
                                          //    '<S5>/Frame_StateMachine'
                                          //    '<S6>/Plan_Twist'

    float SwerveWheelRadius;           // Variable: SwerveWheelRadius
                                          //  Referenced by:
                                          //    '<S3>/Swerve Control'
                                          //    '<S5>/Frame_StateMachine'
                                          //    '<S6>/Plan_Twist'

    float Twist_Planner_AccelerationLimit;
                              // Mask Parameter: Twist_Planner_AccelerationLimit
                                 //  Referenced by: '<S6>/Plan_Twist'

    float u_Swerve_Kinematics_DriveAcceleration;
                        // Mask Parameter: u_Swerve_Kinematics_DriveAcceleration
                           //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_HomeDwellTime;
                            // Mask Parameter: u_Swerve_Kinematics_HomeDwellTime
                               //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_HomeRate;
                                 // Mask Parameter: u_Swerve_Kinematics_HomeRate
                                    //  Referenced by: '<S3>/Swerve Control'

    float u_Swerve_Kinematics_HomeTolerance;
                            // Mask Parameter: u_Swerve_Kinematics_HomeTolerance
                               //  Referenced by: '<S3>/Swerve Control'

    float DiscreteDerivative_ICPrevScaledInput;
                         // Mask Parameter: DiscreteDerivative_ICPrevScaledInput
                            //  Referenced by: '<S68>/UD'

    float PIDController_LowerSaturationLimit;
                           // Mask Parameter: PIDController_LowerSaturationLimit
                              //  Referenced by: '<S50>/Saturation'

    float PIDController_P;             // Mask Parameter: PIDController_P
                                          //  Referenced by: '<S48>/Proportional Gain'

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

    float u_Swerve_Kinematics_SteeringOffset[4];
                           // Mask Parameter: u_Swerve_Kinematics_SteeringOffset
                              //  Referenced by: '<S3>/Swerve Control'

    float Command_Frame_TranslationLeadTime;
                            // Mask Parameter: Command_Frame_TranslationLeadTime
                               //  Referenced by: '<S5>/Frame_StateMachine'

    float PIDController_UpperSaturationLimit;
                           // Mask Parameter: PIDController_UpperSaturationLimit
                              //  Referenced by: '<S50>/Saturation'

    double Constant2_Value;            // Expression: 30
                                          //  Referenced by: '<S67>/Constant2'

    double Constant3_Value;            // Expression: 0.1
                                          //  Referenced by: '<S67>/Constant3'

    double Constant1_Value[4];         // Expression: [1080; 1080; 1080;1080]
                                          //  Referenced by: '<S67>/Constant1'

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
                                  //  Referenced by: '<S76>/Unit Delay'

    float Gain_Gain[2];                // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S76>/Gain'

    float Gain1_Gain[2];               // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S76>/Gain1'

    float UnitDelay_InitialCondition_o;
                             // Computed Parameter: UnitDelay_InitialCondition_o
                                //  Referenced by: '<S87>/Unit Delay'

    float Gain_Gain_e[2];              // Computed Parameter: Gain_Gain_e
                                          //  Referenced by: '<S87>/Gain'

    float Gain1_Gain_a[2];             // Computed Parameter: Gain1_Gain_a
                                          //  Referenced by: '<S87>/Gain1'

    float UnitDelay_InitialCondition_e;
                             // Computed Parameter: UnitDelay_InitialCondition_e
                                //  Referenced by: '<S98>/Unit Delay'

    float Gain_Gain_o[2];              // Computed Parameter: Gain_Gain_o
                                          //  Referenced by: '<S98>/Gain'

    float Gain1_Gain_k[2];             // Computed Parameter: Gain1_Gain_k
                                          //  Referenced by: '<S98>/Gain1'

    float UnitDelay_InitialCondition_l;
                             // Computed Parameter: UnitDelay_InitialCondition_l
                                //  Referenced by: '<S109>/Unit Delay'

    float Gain_Gain_c[2];              // Computed Parameter: Gain_Gain_c
                                          //  Referenced by: '<S109>/Gain'

    float Gain1_Gain_aw[2];            // Computed Parameter: Gain1_Gain_aw
                                          //  Referenced by: '<S109>/Gain1'

    float PlannedTwist_z1_InitialCondition;// Expression: single(0)
                                              //  Referenced by: '<S1>/PlannedTwist_z1'

    float DeadZone_Start;              // Computed Parameter: DeadZone_Start
                                          //  Referenced by: '<S2>/Dead Zone'

    float DeadZone_End;                // Computed Parameter: DeadZone_End
                                          //  Referenced by: '<S2>/Dead Zone'

    float TSamp_WtEt;                  // Computed Parameter: TSamp_WtEt
                                          //  Referenced by: '<S68>/TSamp'

    float DiscreteFilter_NumCoef;  // Computed Parameter: DiscreteFilter_NumCoef
                                      //  Referenced by: '<S62>/Discrete Filter'

    float DiscreteFilter_DenCoef[2];
                                   // Computed Parameter: DiscreteFilter_DenCoef
                                      //  Referenced by: '<S62>/Discrete Filter'

    float DiscreteFilter_InitialStates;
                             // Computed Parameter: DiscreteFilter_InitialStates
                                //  Referenced by: '<S62>/Discrete Filter'

    float Gain_Gain_c5;                // Computed Parameter: Gain_Gain_c5
                                          //  Referenced by: '<S62>/Gain'

    float Gain4_Gain[2];               // Computed Parameter: Gain4_Gain
                                          //  Referenced by: '<S109>/Gain4'

    float Delay_InitialCondition;  // Computed Parameter: Delay_InitialCondition
                                      //  Referenced by: '<S102>/Delay'

    float Gain3_Gain[2];               // Computed Parameter: Gain3_Gain
                                          //  Referenced by: '<S109>/Gain3'

    float Gain2_Gain[4];               // Computed Parameter: Gain2_Gain
                                          //  Referenced by: '<S109>/Gain2'

    float Gain4_Gain_g[2];             // Computed Parameter: Gain4_Gain_g
                                          //  Referenced by: '<S98>/Gain4'

    float Delay_InitialCondition_m;
                                 // Computed Parameter: Delay_InitialCondition_m
                                    //  Referenced by: '<S91>/Delay'

    float Gain3_Gain_o[2];             // Computed Parameter: Gain3_Gain_o
                                          //  Referenced by: '<S98>/Gain3'

    float Gain2_Gain_b[4];             // Computed Parameter: Gain2_Gain_b
                                          //  Referenced by: '<S98>/Gain2'

    float Gain4_Gain_c[2];             // Computed Parameter: Gain4_Gain_c
                                          //  Referenced by: '<S87>/Gain4'

    float Delay_InitialCondition_j;
                                 // Computed Parameter: Delay_InitialCondition_j
                                    //  Referenced by: '<S80>/Delay'

    float Gain3_Gain_p[2];             // Computed Parameter: Gain3_Gain_p
                                          //  Referenced by: '<S87>/Gain3'

    float Gain2_Gain_g[4];             // Computed Parameter: Gain2_Gain_g
                                          //  Referenced by: '<S87>/Gain2'

    float Gain4_Gain_d[2];             // Computed Parameter: Gain4_Gain_d
                                          //  Referenced by: '<S76>/Gain4'

    float Delay_InitialCondition_d;
                                 // Computed Parameter: Delay_InitialCondition_d
                                    //  Referenced by: '<S69>/Delay'

    float Gain3_Gain_i[2];             // Computed Parameter: Gain3_Gain_i
                                          //  Referenced by: '<S76>/Gain3'

    float Gain2_Gain_h[4];             // Computed Parameter: Gain2_Gain_h
                                          //  Referenced by: '<S76>/Gain2'

    float Gain_Gain_h;                 // Computed Parameter: Gain_Gain_h
                                          //  Referenced by: '<S75>/Gain'

    float Gain1_Gain_b;                // Computed Parameter: Gain1_Gain_b
                                          //  Referenced by: '<S75>/Gain1'

    float Saturation_UpperSat;        // Computed Parameter: Saturation_UpperSat
                                         //  Referenced by: '<S77>/Saturation'

    float Saturation_LowerSat;        // Computed Parameter: Saturation_LowerSat
                                         //  Referenced by: '<S77>/Saturation'

    float Gain_Gain_e0;                // Computed Parameter: Gain_Gain_e0
                                          //  Referenced by: '<S86>/Gain'

    float Gain1_Gain_kq;               // Computed Parameter: Gain1_Gain_kq
                                          //  Referenced by: '<S86>/Gain1'

    float Saturation_UpperSat_h;    // Computed Parameter: Saturation_UpperSat_h
                                       //  Referenced by: '<S88>/Saturation'

    float Saturation_LowerSat_n;    // Computed Parameter: Saturation_LowerSat_n
                                       //  Referenced by: '<S88>/Saturation'

    float Gain_Gain_i;                 // Computed Parameter: Gain_Gain_i
                                          //  Referenced by: '<S97>/Gain'

    float Gain1_Gain_g;                // Computed Parameter: Gain1_Gain_g
                                          //  Referenced by: '<S97>/Gain1'

    float Saturation_UpperSat_n;    // Computed Parameter: Saturation_UpperSat_n
                                       //  Referenced by: '<S99>/Saturation'

    float Saturation_LowerSat_m;    // Computed Parameter: Saturation_LowerSat_m
                                       //  Referenced by: '<S99>/Saturation'

    float Gain_Gain_n;                 // Computed Parameter: Gain_Gain_n
                                          //  Referenced by: '<S108>/Gain'

    float Gain1_Gain_e;                // Computed Parameter: Gain1_Gain_e
                                          //  Referenced by: '<S108>/Gain1'

    float Saturation_UpperSat_o;    // Computed Parameter: Saturation_UpperSat_o
                                       //  Referenced by: '<S110>/Saturation'

    float Saturation_LowerSat_ny;  // Computed Parameter: Saturation_LowerSat_ny
                                      //  Referenced by: '<S110>/Saturation'

    float Gain_Gain_eq;                // Computed Parameter: Gain_Gain_eq
                                          //  Referenced by: '<Root>/Gain'

    float Gain1_Gain_h;                // Computed Parameter: Gain1_Gain_h
                                          //  Referenced by: '<Root>/Gain1'

    bool ready_Y0;                     // Computed Parameter: ready_Y0
                                          //  Referenced by: '<S1>/ready'

    bool Ready_z1_InitialCondition;    // Expression: false
                                          //  Referenced by: '<S1>/Ready_z1'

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
//  Block '<S68>/Data Type Duplicate' : Unused code path elimination
//  Block '<S78>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S79>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S89>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S90>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S100>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S101>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S111>/Zero-Order Hold' : Eliminated since input and output rates are identical
//  Block '<S112>/Zero-Order Hold' : Eliminated since input and output rates are identical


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
//  '<S5>'   : 'SwerveControl/Chassis_Control_Enabled/Command_Frame'
//  '<S6>'   : 'SwerveControl/Chassis_Control_Enabled/Twist_Planner'
//  '<S7>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/Heading_StateMachine'
//  '<S8>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller'
//  '<S9>'   : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Anti-windup'
//  '<S10>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/D Gain'
//  '<S11>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/External Derivative'
//  '<S12>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter'
//  '<S13>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter ICs'
//  '<S14>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/I Gain'
//  '<S15>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain'
//  '<S16>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain Fdbk'
//  '<S17>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator'
//  '<S18>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator ICs'
//  '<S19>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Copy'
//  '<S20>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Gain'
//  '<S21>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/P Copy'
//  '<S22>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Parallel P Gain'
//  '<S23>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Reset Signal'
//  '<S24>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation'
//  '<S25>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation Fdbk'
//  '<S26>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum'
//  '<S27>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum Fdbk'
//  '<S28>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode'
//  '<S29>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode Sum'
//  '<S30>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Integral'
//  '<S31>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Ngain'
//  '<S32>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/postSat Signal'
//  '<S33>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preInt Signal'
//  '<S34>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preSat Signal'
//  '<S35>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Anti-windup/Disabled'
//  '<S36>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/D Gain/Disabled'
//  '<S37>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/External Derivative/Disabled'
//  '<S38>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter/Disabled'
//  '<S39>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Filter ICs/Disabled'
//  '<S40>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/I Gain/Disabled'
//  '<S41>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain/Passthrough'
//  '<S42>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Ideal P Gain Fdbk/Disabled'
//  '<S43>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator/Disabled'
//  '<S44>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Integrator ICs/Disabled'
//  '<S45>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Copy/Disabled wSignal Specification'
//  '<S46>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/N Gain/Disabled'
//  '<S47>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/P Copy/Disabled'
//  '<S48>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Parallel P Gain/Internal Parameters'
//  '<S49>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Reset Signal/Disabled'
//  '<S50>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation/Enabled'
//  '<S51>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Saturation Fdbk/Disabled'
//  '<S52>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum/Passthrough_P'
//  '<S53>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Sum Fdbk/Disabled'
//  '<S54>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode/Disabled'
//  '<S55>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tracking Mode Sum/Passthrough'
//  '<S56>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Integral/TsSignalSpecification'
//  '<S57>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/Tsamp - Ngain/Passthrough'
//  '<S58>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/postSat Signal/Forward_Path'
//  '<S59>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preInt Signal/Internal PreInt'
//  '<S60>'  : 'SwerveControl/Chassis_Control_Enabled/1_Heading_Control/PID Controller/preSat Signal/Forward_Path'
//  '<S61>'  : 'SwerveControl/Chassis_Control_Enabled/2_Swerve_Kinematics/Swerve Control'
//  '<S62>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Accel_Feedforward'
//  '<S63>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1'
//  '<S64>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2'
//  '<S65>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3'
//  '<S66>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4'
//  '<S67>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Wheel_Sync_Current'
//  '<S68>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Accel_Feedforward/Discrete Derivative'
//  '<S69>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC'
//  '<S70>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/error feedback'
//  '<S71>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/extended state observer'
//  '<S72>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/input saturation'
//  '<S73>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/rZOH'
//  '<S74>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/yZOH'
//  '<S75>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/error feedback/first order'
//  '<S76>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/extended state observer/discrete time'
//  '<S77>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/input saturation/enabled'
//  '<S78>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/rZOH/enabled'
//  '<S79>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control1/ADRC/yZOH/enabled'
//  '<S80>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC'
//  '<S81>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/error feedback'
//  '<S82>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/extended state observer'
//  '<S83>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/input saturation'
//  '<S84>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/rZOH'
//  '<S85>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/yZOH'
//  '<S86>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/error feedback/first order'
//  '<S87>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/extended state observer/discrete time'
//  '<S88>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/input saturation/enabled'
//  '<S89>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/rZOH/enabled'
//  '<S90>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control2/ADRC/yZOH/enabled'
//  '<S91>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC'
//  '<S92>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/error feedback'
//  '<S93>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/extended state observer'
//  '<S94>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/input saturation'
//  '<S95>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/rZOH'
//  '<S96>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/yZOH'
//  '<S97>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/error feedback/first order'
//  '<S98>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/extended state observer/discrete time'
//  '<S99>'  : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/input saturation/enabled'
//  '<S100>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/rZOH/enabled'
//  '<S101>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control3/ADRC/yZOH/enabled'
//  '<S102>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC'
//  '<S103>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/error feedback'
//  '<S104>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/extended state observer'
//  '<S105>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/input saturation'
//  '<S106>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/rZOH'
//  '<S107>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/yZOH'
//  '<S108>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/error feedback/first order'
//  '<S109>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/extended state observer/discrete time'
//  '<S110>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/input saturation/enabled'
//  '<S111>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/rZOH/enabled'
//  '<S112>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Active Disturbance Rejection Control4/ADRC/yZOH/enabled'
//  '<S113>' : 'SwerveControl/Chassis_Control_Enabled/3_Wheel_Drive_Control/Wheel_Sync_Current/Sync_Current_Calc'
//  '<S114>' : 'SwerveControl/Chassis_Control_Enabled/Command_Frame/Frame_StateMachine'
//  '<S115>' : 'SwerveControl/Chassis_Control_Enabled/Twist_Planner/Plan_Twist'

#endif                                 // SwerveControl_h_

//
// File trailer for generated code.
//
// [EOF]
//
