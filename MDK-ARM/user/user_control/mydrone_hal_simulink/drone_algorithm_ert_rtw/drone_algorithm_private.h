/*
 * File: drone_algorithm_private.h
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.82
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Sat Dec 19 20:24:06 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef drone_algorithm_private_h_
#define drone_algorithm_private_h_
#include "rtwtypes.h"
#include "zero_crossing_types.h"
#include "drone_algorithm_types.h"
#include "drone_algorithm.h"

extern real32_T rt_roundf_snf(real32_T u);
extern real32_T rt_atan2f_snf(real32_T u0, real32_T u1);
extern real32_T look1_iflf_linlcapw(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex);
extern int16_T look1_is16bflftfIs16_linlcapw(int16_T u0, const real32_T bp0[],
  const real32_T table[], uint32_T maxIndex);

#endif                                 /* drone_algorithm_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
