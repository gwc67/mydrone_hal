/*
 * File: pos_pid.h
 *
 * Code generated for Simulink model 'mydrone_hal_simulink'.
 *
 * Model version                  : 1.55
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Mon Dec 14 10:08:06 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef pos_pid_h_
#define pos_pid_h_
#ifndef mydrone_hal_simulink_COMMON_INCLUDES_
#define mydrone_hal_simulink_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                               /* mydrone_hal_simulink_COMMON_INCLUDES_ */

/* Block states (default storage) for system '<S3>/POS_PID ' */
typedef struct {
  real32_T UnitDelay1_DSTATE;          /* '<S62>/Unit Delay1' */
  real32_T UnitDelay_DSTATE;           /* '<S62>/Unit Delay' */
  real32_T UnitDelay_DSTATE_g;         /* '<S69>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_n;        /* '<S61>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_gs;        /* '<S61>/Unit Delay' */
  real32_T UnitDelay_DSTATE_e;         /* '<S66>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_a;        /* '<S63>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_m;         /* '<S63>/Unit Delay' */
  real32_T UnitDelay_DSTATE_c;         /* '<S72>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_l;        /* '<S64>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_l;         /* '<S64>/Unit Delay' */
  real32_T UnitDelay_DSTATE_p;         /* '<S75>/Unit Delay' */
  real32_T Memory_PreviousInput;       /* '<S68>/Memory' */
  real32_T Memory_PreviousInput_b;     /* '<S65>/Memory' */
  real32_T Memory_PreviousInput_d;     /* '<S74>/Memory' */
  real32_T start_point[2];             /* '<S58>/MATLAB Function' */
  real32_T last_target_point[2];       /* '<S58>/MATLAB Function' */
  real32_T theta_1_c;                  /* '<S58>/MATLAB Function' */
  real32_T modulus;                    /* '<S58>/MATLAB Function' */
  int16_T Memory_PreviousInput_i;      /* '<S71>/Memory' */
  uint8_T center_stable_cnt;           /* '<S58>/MATLAB Function3' */
  uint8_T alt_stable_cnt;              /* '<S58>/MATLAB Function3' */
  uint8_T yaw_stable_cnt;              /* '<S58>/MATLAB Function3' */
} DW_pos_pid_T;

extern void pos_pid(int16_T rtu_radar_data, real32_T rtu_radar_data_h, real32_T
                    rtu_radar_data_b, real32_T rtu_radar_data_a, real32_T
                    rtu_radar_data_d, int16_T rtu_radar_data_k, int16_T
                    rtu_radar_data_e, int16_T rtu_target, int16_T rtu_target_k,
                    int16_T rtu_target_f, int16_T rtu_target_fr, int16_T
                    rty_body_vel[2], int16_T *rty_body_vel_h, int16_T
                    *rty_body_vel_b, boolean_T *rty_center_stable, boolean_T
                    *rty_alt_stable, boolean_T *rty_yaw_stable, DW_pos_pid_T
                    *localDW);

#endif                                 /* pos_pid_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
