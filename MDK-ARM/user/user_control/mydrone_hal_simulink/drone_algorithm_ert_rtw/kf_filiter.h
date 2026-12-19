/*
 * File: kf_filiter.h
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.78
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Sat Dec 19 17:40:12 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef kf_filiter_h_
#define kf_filiter_h_
#ifndef drone_algorithm_COMMON_INCLUDES_
#define drone_algorithm_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* drone_algorithm_COMMON_INCLUDES_ */

#include "drone_algorithm_types.h"

/* Block signals for system '<Root>/kf_filiter' */
typedef struct {
  uint8_T R_state;                     /* '<S3>/vel_sensor_task' */
} B_vel_fusion_task_T;

/* Block states (default storage) for system '<Root>/kf_filiter' */
typedef struct {
  real32_T MemoryP_DSTATE[4];          /* '<S43>/MemoryP' */
  real32_T MemoryX_DSTATE[2];          /* '<S43>/MemoryX' */
  uint8_T is_active_c6_drone_algorithm;/* '<S3>/vel_sensor_task' */
  uint8_T is_c6_drone_algorithm;       /* '<S3>/vel_sensor_task' */
  boolean_T icLoad;                    /* '<S43>/MemoryP' */
  boolean_T icLoad_a;                  /* '<S43>/MemoryX' */
} DW_vel_fusion_task_T;

extern void vel_fusion_task_Init(DW_vel_fusion_task_T *localDW);
extern void vel_fusion_task(const of_sensor *rtu_anoof, const radar_vel_T
  *rtu_radar, int16_T rty_fused_velx[2], B_vel_fusion_task_T *localB,
  DW_vel_fusion_task_T *localDW);

#endif                                 /* kf_filiter_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
