//
// Sponsored License - for use in support of a program or activity
// sponsored by MathWorks.  Not for government, commercial or other
// non-sponsored organizational use.
//
// File: SwerveControl_private.h
//
// Code generated for Simulink model 'SwerveControl'.
//
// Model version                  : 1.39
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Sun Dec 20 21:16:16 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex-M
// Code generation objectives:
//    1. Execution efficiency
//    2. RAM efficiency
// Validation result: Not run
//
#ifndef SwerveControl_private_h_
#define SwerveControl_private_h_
#include <stdbool.h>
#include <stdint.h>
#include "complex_types.h"
#include "multiword_types.h"
#include "SwerveControl_types.h"

// Private macros used by the generated code to access rtModel
#ifndef rtmSetTFinal
#define rtmSetTFinal(rtm, val)         ((rtm)->Timing.tFinal = (val))
#endif

extern float rt_hypotf_snf(float u0, float u1);
extern float rt_atan2f_snf(float u0, float u1);

#endif                                 // SwerveControl_private_h_

//
// File trailer for generated code.
//
// [EOF]
//
