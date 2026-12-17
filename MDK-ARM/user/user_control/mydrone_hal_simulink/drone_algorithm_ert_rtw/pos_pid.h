/*
 * File: pos_pid.h
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.62
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Thu Dec 17 09:54:31 2026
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

/* Block states (default storage) for system '<Root>/POS_PID ' */
typedef struct {
  real32_T UnitDelay1_DSTATE;          /* '<S8>/Unit Delay1' */
  real32_T UnitDelay_DSTATE;           /* '<S8>/Unit Delay' */
  real32_T UnitDelay_DSTATE_g;         /* '<S15>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_n;        /* '<S7>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_gs;        /* '<S7>/Unit Delay' */
  real32_T UnitDelay_DSTATE_e;         /* '<S12>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_a;        /* '<S9>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_m;         /* '<S9>/Unit Delay' */
  real32_T UnitDelay_DSTATE_c;         /* '<S18>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_l;        /* '<S10>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_l;         /* '<S10>/Unit Delay' */
  real32_T UnitDelay_DSTATE_p;         /* '<S21>/Unit Delay' */
  real32_T Memory_PreviousInput;       /* '<S14>/Memory' */
  real32_T Memory_PreviousInput_b;     /* '<S11>/Memory' */
  real32_T Memory_PreviousInput_d;     /* '<S20>/Memory' */
  real32_T start_point[2];             /* '<S4>/MATLAB Function' */
  real32_T last_target_point[2];       /* '<S4>/MATLAB Function' */
  real32_T theta_1_c;                  /* '<S4>/MATLAB Function' */
  real32_T modulus;                    /* '<S4>/MATLAB Function' */
  int16_T Memory_PreviousInput_i;      /* '<S17>/Memory' */
  uint8_T center_stable_cnt;           /* '<S4>/MATLAB Function3' */
  uint8_T alt_stable_cnt;              /* '<S4>/MATLAB Function3' */
  uint8_T yaw_stable_cnt;              /* '<S4>/MATLAB Function3' */
} DW_pos_pid_T;

/* Invariant block signals for system '<Root>/POS_PID ' */
typedef struct {
  const real32_T Gain;                 /* '<S11>/Gain' */
  const real32_T Gain_d;               /* '<S14>/Gain' */
  const real32_T Gain_c;               /* '<S17>/Gain' */
  const real32_T Gain_m;               /* '<S20>/Gain' */
  const uint8_T Switch[3];             /* '<S4>/Switch' */
} ConstB_pos_pid_T;

extern void pos_pid(const radar_sensor_T *rtu_radar_data, const target_point_T
                    *rtu_target, stable_T *rty_stable, body_vel_T *rty_body_vel,
                    const ConstB_pos_pid_T *localC, DW_pos_pid_T *localDW);

#endif                                 /* pos_pid_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
