/*
 * File: pos_pid.h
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

#ifndef pos_pid_h_
#define pos_pid_h_
#ifndef drone_algorithm_COMMON_INCLUDES_
#define drone_algorithm_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* drone_algorithm_COMMON_INCLUDES_ */

#include "drone_algorithm_types.h"
#include "zero_crossing_types.h"

/* Block states (default storage) for system '<Root>/POS_PID ' */
typedef struct {
  real32_T UnitDelay1_DSTATE;          /* '<S10>/Unit Delay1' */
  real32_T UnitDelay_DSTATE;           /* '<S10>/Unit Delay' */
  real32_T Delay2_DSTATE;              /* '<S32>/Delay2' */
  real32_T Delay_DSTATE;               /* '<S32>/Delay' */
  real32_T UnitDelay1_DSTATE_g;        /* '<S8>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_m;         /* '<S8>/Unit Delay' */
  real32_T Delay2_DSTATE_a;            /* '<S18>/Delay2' */
  real32_T Delay_DSTATE_j;             /* '<S18>/Delay' */
  real32_T UnitDelay1_DSTATE_d;        /* '<S9>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_d;         /* '<S9>/Unit Delay' */
  real32_T Delay2_DSTATE_i;            /* '<S25>/Delay2' */
  real32_T Delay_DSTATE_b;             /* '<S25>/Delay' */
  real32_T UnitDelay1_DSTATE_g3;       /* '<S11>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_g;         /* '<S11>/Unit Delay' */
  real32_T Delay2_DSTATE_c;            /* '<S39>/Delay2' */
  real32_T Delay_DSTATE_bf;            /* '<S39>/Delay' */
  real32_T Memory_PreviousInput;       /* '<S29>/Memory' */
  real32_T Memory_PreviousInput_n;     /* '<S15>/Memory' */
  real32_T Memory_PreviousInput_nu;    /* '<S36>/Memory' */
  real32_T start_point[2];             /* '<S5>/MATLAB Function' */
  real32_T last_target_point[2];       /* '<S5>/MATLAB Function' */
  real32_T theta_1_c;                  /* '<S5>/MATLAB Function' */
  real32_T modulus;                    /* '<S5>/MATLAB Function' */
  int16_T Memory_PreviousInput_m;      /* '<S22>/Memory' */
  uint8_T center_stable_cnt;           /* '<S5>/MATLAB Function3' */
  uint8_T alt_stable_cnt;              /* '<S5>/MATLAB Function3' */
  uint8_T yaw_stable_cnt;              /* '<S5>/MATLAB Function3' */
} DW_pos_pid_T;

/* Zero-crossing (trigger) state for system '<Root>/POS_PID ' */
typedef struct {
  ZCSigState Delay2_Reset_ZCE;         /* '<S32>/Delay2' */
  ZCSigState Delay_Reset_ZCE;          /* '<S32>/Delay' */
  ZCSigState Delay2_Reset_ZCE_k;       /* '<S18>/Delay2' */
  ZCSigState Delay_Reset_ZCE_m;        /* '<S18>/Delay' */
  ZCSigState Delay2_Reset_ZCE_a;       /* '<S25>/Delay2' */
  ZCSigState Delay_Reset_ZCE_j;        /* '<S25>/Delay' */
  ZCSigState Delay2_Reset_ZCE_i;       /* '<S39>/Delay2' */
  ZCSigState Delay_Reset_ZCE_f;        /* '<S39>/Delay' */
} ZCE_pos_pid_T;

/* Invariant block signals for system '<Root>/POS_PID ' */
typedef struct {
  const uint8_T Switch[3];             /* '<S5>/Switch' */
} ConstB_pos_pid_T;

extern void pos_pid(const radar_sensor_T *rtu_radar_data, const target_point_T
                    *rtu_target, uint8_T rtu_reset_signal, stable_T *rty_stable,
                    body_vel_T *rty_body_vel, const ConstB_pos_pid_T *localC,
                    DW_pos_pid_T *localDW, ZCE_pos_pid_T *localZCE);

#endif                                 /* pos_pid_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
