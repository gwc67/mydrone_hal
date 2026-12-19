/*
 * File: drone_algorithm.c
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

#include "drone_algorithm.h"
#include "dkf_filiter.h"
#include "kf_filiter.h"
#include "pos_pid.h"
#include "rtwtypes.h"
#include "drone_algorithm_types.h"
#include "drone_algorithm_private.h"

/* Exported block signals */
real32_T vel[2];                       /* '<S4>/Signal Conversion' */
real32_T lenght_err;                   /* '<S5>/MATLAB Function3' */
real32_T theta_1;                      /* '<S5>/MATLAB Function' */
real32_T world_vel[2];                 /* '<S4>/MATLAB Function1' */

/* Exported block parameters */
real32_T pos_pid_ki = 0.3F;            /* Variable: pos_pid_ki
                                        * Referenced by:
                                        *   '<S13>/Constant3'
                                        *   '<S27>/Constant3'
                                        */
real32_T pos_pid_kp = 0.35F;           /* Variable: pos_pid_kp
                                        * Referenced by:
                                        *   '<S14>/Constant'
                                        *   '<S28>/Constant'
                                        */
real32_T pos_pid_z_ki = 0.3F;          /* Variable: pos_pid_z_ki
                                        * Referenced by: '<S20>/Constant3'
                                        */
real32_T pos_pid_z_kp = 0.3F;          /* Variable: pos_pid_z_kp
                                        * Referenced by: '<S21>/Constant'
                                        */
real32_T pos_yaw_ki = 0.2F;            /* Variable: pos_yaw_ki
                                        * Referenced by: '<S34>/Constant3'
                                        */
real32_T pos_yaw_kp = 0.4F;            /* Variable: pos_yaw_kp
                                        * Referenced by: '<S35>/Constant'
                                        */
real32_T vel_intrgral_min = -10.0F;    /* Variable: vel_intrgral_min
                                        * Referenced by:
                                        *   '<S16>/Saturation'
                                        *   '<S23>/Saturation'
                                        *   '<S30>/Saturation'
                                        */
real32_T vel_out_max = 20.0F;          /* Variable: vel_out_max
                                        * Referenced by:
                                        *   '<S8>/Saturation'
                                        *   '<S9>/Saturation'
                                        *   '<S10>/Saturation'
                                        *   '<S11>/Saturation'
                                        *   '<S17>/Saturation'
                                        *   '<S24>/Saturation'
                                        *   '<S31>/Saturation'
                                        *   '<S38>/Saturation'
                                        */
real32_T vel_out_min = -20.0F;         /* Variable: vel_out_min
                                        * Referenced by:
                                        *   '<S8>/Saturation'
                                        *   '<S9>/Saturation'
                                        *   '<S10>/Saturation'
                                        *   '<S11>/Saturation'
                                        *   '<S17>/Saturation'
                                        *   '<S24>/Saturation'
                                        *   '<S31>/Saturation'
                                        *   '<S38>/Saturation'
                                        */

/* Exported data definition */

/* Const memory section */
/* Definition for custom storage class: Const */
const real32_T kd_gain_table[4] = { 1.2F, 1.0F, 0.8F, 0.6F } ;/* Referenced by:
                                                               * '<S12>/Constant2'
                                                               * '<S19>/Constant2'
                                                               * '<S26>/Constant2'
                                                               * '<S33>/Constant2'
                                                               */

const real32_T ki_gain_table[4] = { 1.8F, 1.0F, 0.8F, 0.4F } ;/* Referenced by:
                                                               * '<S13>/Constant2'
                                                               * '<S20>/Constant2'
                                                               * '<S27>/Constant2'
                                                               * '<S34>/Constant2'
                                                               */

const real32_T kp_gain_table[4] = { 1.0F, 1.2F, 1.8F, 2.5F } ;/* Referenced by:
                                                               * '<S14>/Constant2'
                                                               * '<S21>/Constant2'
                                                               * '<S28>/Constant2'
                                                               * '<S35>/Constant2'
                                                               */

const real32_T pos_err_table[4] = { 0.0F, 15.0F, 50.0F, 80.0F } ;/* Referenced by:
                                                                  * '<S12>/Constant1'
                                                                  * '<S13>/Constant1'
                                                                  * '<S14>/Constant1'
                                                                  * '<S19>/Constant1'
                                                                  * '<S20>/Constant1'
                                                                  * '<S21>/Constant1'
                                                                  * '<S26>/Constant1'
                                                                  * '<S27>/Constant1'
                                                                  * '<S28>/Constant1'
                                                                  */

/* Block signals (default storage) */
B_drone_algorithm_T drone_algorithm_B;

/* Block states (default storage) */
DW_drone_algorithm_T drone_algorithm_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_drone_algorithm_T drone_algorithm_PrevZCX;

/* External inputs (root inport signals with default storage) */
ExtU_drone_algorithm_T drone_algorithm_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_drone_algorithm_T drone_algorithm_Y;

/* Real-time model */
static RT_MODEL_drone_algorithm_T drone_algorithm_M_;
RT_MODEL_drone_algorithm_T *const drone_algorithm_M = &drone_algorithm_M_;
real32_T look1_iflf_linlcapw(real32_T u0, const real32_T bp0[], const real32_T
  table[], uint32_T maxIndex)
{
  real32_T frac;
  real32_T y;
  uint32_T bpIdx;

  /* Column-major Lookup 1-D
     Search method: 'linear'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'linear'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    bpIdx = 0U;
    frac = 0.0F;
  } else if (u0 < bp0[maxIndex]) {
    /* Linear Search */
    for (bpIdx = maxIndex >> 1U; u0 < bp0[bpIdx]; bpIdx--) {
    }

    while (u0 >= bp0[bpIdx + 1U]) {
      bpIdx++;
    }

    frac = (u0 - bp0[bpIdx]) / (bp0[bpIdx + 1U] - bp0[bpIdx]);
  } else {
    bpIdx = maxIndex;
    frac = 0.0F;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'portable wrapping'
   */
  if (bpIdx == maxIndex) {
    y = table[bpIdx];
  } else {
    real32_T yL_0d0;
    yL_0d0 = table[bpIdx];
    y = (table[bpIdx + 1U] - yL_0d0) * frac + yL_0d0;
  }

  return y;
}

int16_T look1_is16bflftfIs16_linlcapw(int16_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex)
{
  real32_T frac;
  uint32_T bpIdx;
  int16_T y;

  /* Column-major Lookup 1-D
     Search method: 'linear'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'linear'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'on'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 < bp0[0U]) {
    bpIdx = 0U;
    frac = 0.0F;
  } else if (u0 < bp0[maxIndex]) {
    /* Linear Search */
    for (bpIdx = maxIndex >> 1U; u0 < bp0[bpIdx]; bpIdx--) {
    }

    while (u0 >= bp0[bpIdx + 1U]) {
      bpIdx++;
    }

    frac = ((real32_T)u0 - bp0[bpIdx]) / (bp0[bpIdx + 1U] - bp0[bpIdx]);
  } else {
    bpIdx = maxIndex;
    frac = 0.0F;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'on'
     Overflow mode: 'portable wrapping'
   */
  if (bpIdx == maxIndex) {
    real32_T tmp;
    tmp = truncf(table[bpIdx]);
    if (rtIsNaNF(tmp) || rtIsInfF(tmp)) {
      tmp = 0.0F;
    } else {
      tmp = fmodf(tmp, 65536.0F);
    }

    y = (int16_T)(tmp < 0.0F ? (int32_T)(int16_T)-(int16_T)(uint16_T)-tmp :
                  (int32_T)(int16_T)(uint16_T)tmp);
  } else {
    real32_T tmp;
    real32_T yL_0d0;
    yL_0d0 = table[bpIdx];
    tmp = truncf(yL_0d0);
    if (rtIsNaNF(tmp) || rtIsInfF(tmp)) {
      tmp = 0.0F;
    } else {
      tmp = fmodf(tmp, 65536.0F);
    }

    frac = truncf((table[bpIdx + 1U] - yL_0d0) * frac);
    if (rtIsNaNF(frac) || rtIsInfF(frac)) {
      frac = 0.0F;
    } else {
      frac = fmodf(frac, 65536.0F);
    }

    y = (int16_T)((int16_T)(tmp < 0.0F ? (int32_T)(int16_T)-(int16_T)(uint16_T)
      -tmp : (int32_T)(int16_T)(uint16_T)tmp) + (int16_T)(frac < 0.0F ? (int32_T)
      (int16_T)-(int16_T)(uint16_T)-frac : (int32_T)(int16_T)(uint16_T)frac));
  }

  return y;
}

/* Model step function for TID0 */
void drone_algorithm_step0(void)       /* Sample time: [0.001s, 0.0s] */
{
  /* (no output/update code required) */
}

/* Model step function for TID1 */
void drone_algorithm_step1(void)       /* Sample time: [0.01s, 0.0s] */
{
  of_sensor rtb_BusCreator;
  radar_sensor_T rtb_BusCreator1;
  radar_vel_T rtb_BusCreator3;
  target_point_T rtb_BusCreator2;
  int16_T rtb_TmpSignalConversionAtMATLAB[2];
  int16_T rtb_TmpSignalConversionAtMATL_m[2];

  /* SignalConversion generated from: '<Root>/MATLAB Function' incorporates:
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   */
  rtb_TmpSignalConversionAtMATLAB[0] = drone_algorithm_U.of1_velx;
  rtb_TmpSignalConversionAtMATLAB[1] = drone_algorithm_U.of1_vely;

  /* SignalConversion generated from: '<Root>/MATLAB Function' incorporates:
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In2'
   */
  rtb_TmpSignalConversionAtMATL_m[0] = drone_algorithm_U.radar_vel_x;
  rtb_TmpSignalConversionAtMATL_m[1] = drone_algorithm_U.radar_vel_y;

  /* Outport: '<Root>/vy_est' incorporates:
   *  Inport: '<Root>/a_imu'
   *  Inport: '<Root>/flag_flow'
   *  Inport: '<Root>/flag_radar'
   *  MATLAB Function: '<Root>/MATLAB Function'
   *  Outport: '<Root>/vx_est'
   */
  dkf_filiter(drone_algorithm_U.a_imu, rtb_TmpSignalConversionAtMATLAB,
              rtb_TmpSignalConversionAtMATL_m, drone_algorithm_U.flag_flow,
              drone_algorithm_U.flag_radar, &drone_algorithm_Y.vx_est,
              &drone_algorithm_Y.vy_est, &drone_algorithm_DW.sf_MATLABFunction);

  /* BusCreator: '<Root>/Bus Creator' incorporates:
   *  Inport: '<Root>/In12'
   *  Inport: '<Root>/In6'
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   *  Inport: '<Root>/In9'
   */
  rtb_BusCreator.of_work_status = drone_algorithm_U.of_work_status;
  rtb_BusCreator.of1_state = drone_algorithm_U.of1_state;
  rtb_BusCreator.of1_velx = drone_algorithm_U.of1_velx;
  rtb_BusCreator.of1_vely = drone_algorithm_U.of1_vely;
  rtb_BusCreator.of_distance = drone_algorithm_U.of_distance;

  /* BusCreator: '<Root>/Bus Creator3' incorporates:
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In17'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In3'
   */
  rtb_BusCreator3.radar_vel_x = drone_algorithm_U.radar_vel_x;
  rtb_BusCreator3.radar_vel_y = drone_algorithm_U.radar_vel_y;
  rtb_BusCreator3.radar_vel_z = drone_algorithm_U.radar_vel_z;
  rtb_BusCreator3.vel_lost = drone_algorithm_U.vel_lost;

  /* Outputs for Atomic SubSystem: '<Root>/kf_filiter' */
  vel_fusion_task(&rtb_BusCreator, &rtb_BusCreator3,
                  rtb_TmpSignalConversionAtMATLAB, &drone_algorithm_B.kf_filiter,
                  &drone_algorithm_DW.kf_filiter);

  /* End of Outputs for SubSystem: '<Root>/kf_filiter' */

  /* Outport: '<Root>/fused_velx' */
  drone_algorithm_Y.fused_velx = rtb_TmpSignalConversionAtMATLAB[0];

  /* Outport: '<Root>/fused_vely' */
  drone_algorithm_Y.fused_vely = rtb_TmpSignalConversionAtMATLAB[1];

  /* BusCreator: '<Root>/Bus Creator1' incorporates:
   *  Inport: '<Root>/In10'
   *  Inport: '<Root>/In11'
   *  Inport: '<Root>/In18'
   *  Inport: '<Root>/In19'
   *  Inport: '<Root>/In20'
   *  Inport: '<Root>/In4'
   *  Inport: '<Root>/In5'
   */
  rtb_BusCreator1.radar_posx = drone_algorithm_U.radar_posx;
  rtb_BusCreator1.radar_posy = drone_algorithm_U.radar_posy;
  rtb_BusCreator1.radar_posz = drone_algorithm_U.radar_posz;
  rtb_BusCreator1.qw = drone_algorithm_U.qw;
  rtb_BusCreator1.qx = drone_algorithm_U.qx;
  rtb_BusCreator1.qy = drone_algorithm_U.qy;
  rtb_BusCreator1.qz = drone_algorithm_U.qz;

  /* BusCreator: '<Root>/Bus Creator2' incorporates:
   *  Inport: '<Root>/In13'
   *  Inport: '<Root>/In14'
   *  Inport: '<Root>/In15'
   *  Inport: '<Root>/In16'
   */
  rtb_BusCreator2.target_x = drone_algorithm_U.target_x;
  rtb_BusCreator2.target_y = drone_algorithm_U.target_y;
  rtb_BusCreator2.target_z = drone_algorithm_U.target_z;
  rtb_BusCreator2.target_yaw = drone_algorithm_U.target_yaw;

  /* Outputs for Atomic SubSystem: '<Root>/POS_PID ' */

  /* Outport: '<Root>/stable' incorporates:
   *  Inport: '<Root>/reset_signal'
   *  Outport: '<Root>/body_vel'
   */
  pos_pid(&rtb_BusCreator1, &rtb_BusCreator2, drone_algorithm_U.reset_signal,
          &drone_algorithm_Y.body_vel, &drone_algorithm_Y.stable,
          &drone_algorithm_ConstB.POS_PID, &drone_algorithm_DW.POS_PID,
          &drone_algorithm_PrevZCX.POS_PID);

  /* End of Outputs for SubSystem: '<Root>/POS_PID ' */
}

/* Model initialize function */
void drone_algorithm_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (drone_algorithm_M)->Timing.TaskCounters.cLimit[0] = 1;
  (drone_algorithm_M)->Timing.TaskCounters.cLimit[1] = 10;
  drone_algorithm_PrevZCX.POS_PID.Delay2_Reset_ZCE = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay_Reset_ZCE = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay2_Reset_ZCE_k = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay_Reset_ZCE_m = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay2_Reset_ZCE_a = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay_Reset_ZCE_j = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay2_Reset_ZCE_i = UNINITIALIZED_ZCSIG;
  drone_algorithm_PrevZCX.POS_PID.Delay_Reset_ZCE_f = UNINITIALIZED_ZCSIG;

  /* SystemInitialize for MATLAB Function: '<Root>/MATLAB Function' */
  dkf_filiter_Init(&drone_algorithm_DW.sf_MATLABFunction);

  /* SystemInitialize for Atomic SubSystem: '<Root>/kf_filiter' */
  vel_fusion_task_Init(&drone_algorithm_DW.kf_filiter);

  /* End of SystemInitialize for SubSystem: '<Root>/kf_filiter' */
}

/* Model terminate function */
void drone_algorithm_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
