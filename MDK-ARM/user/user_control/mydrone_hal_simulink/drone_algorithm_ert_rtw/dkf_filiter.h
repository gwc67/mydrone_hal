/*
 * File: dkf_filiter.h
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

#ifndef dkf_filiter_h_
#define dkf_filiter_h_
#ifndef drone_algorithm_COMMON_INCLUDES_
#define drone_algorithm_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* drone_algorithm_COMMON_INCLUDES_ */

#include "drone_algorithm_types.h"

/* Block states (default storage) for system '<Root>/MATLAB Function' */
typedef struct {
  real_T H[8];                         /* '<Root>/MATLAB Function' */
  real32_T Ts;                         /* '<Root>/MATLAB Function' */
  real32_T x[4];                       /* '<Root>/MATLAB Function' */
  real32_T P[16];                      /* '<Root>/MATLAB Function' */
  real32_T F[16];                      /* '<Root>/MATLAB Function' */
  real32_T Q[16];                      /* '<Root>/MATLAB Function' */
  real32_T R_flow[4];                  /* '<Root>/MATLAB Function' */
  real32_T R_radar[4];                 /* '<Root>/MATLAB Function' */
  real32_T F2[16];                     /* '<Root>/MATLAB Function' */
  real32_T F10[16];                    /* '<Root>/MATLAB Function' */
  real32_T Qd_flow[16];                /* '<Root>/MATLAB Function' */
  real32_T Qd_radar[16];               /* '<Root>/MATLAB Function' */
  real32_T x_hist[60];                 /* '<Root>/MATLAB Function' */
  real32_T P_hist[240];                /* '<Root>/MATLAB Function' */
  int32_T delay_flow;                  /* '<Root>/MATLAB Function' */
  int32_T delay_radar;                 /* '<Root>/MATLAB Function' */
  int32_T hist_idx;                    /* '<Root>/MATLAB Function' */
  int32_T hist_len;                    /* '<Root>/MATLAB Function' */
  boolean_T x_not_empty;               /* '<Root>/MATLAB Function' */
} DW_dkf_filiter_T;

extern void dkf_filiter_Init(DW_dkf_filiter_T *localDW);
extern void dkf_filiter(const real32_T rtu_imu_acc[2], const of_sensor
  *rtu_of_sensor_data, const radar_vel_T *rtu_radar_vel_data, int16_T
  *rty_fused_vel_x, int16_T *rty_fused_vel_y, DW_dkf_filiter_T *localDW);

#endif                                 /* dkf_filiter_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
