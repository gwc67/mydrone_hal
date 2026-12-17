/*
 * File: pos_pid.c
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.64
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Thu Dec 17 17:47:30 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "drone_algorithm_types.h"
#include "rtwtypes.h"
#include "pos_pid.h"
#include <math.h>
#include "drone_algorithm_private.h"
#include "rt_nonfinite.h"
#include "zero_crossing_types.h"
#include "rt_defines.h"

/* Includes for objects with custom storage classes */
#include "drone_algorithm.h"

real32_T rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (rtIsNaNF(u0) || rtIsNaNF(u1)) {
    y = (rtNaNF);
  } else if (rtIsInfF(u0) && rtIsInfF(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0F) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0F) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2f((real32_T)tmp, (real32_T)tmp_0);
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = atan2f(u0, u1);
  }

  return y;
}

/* Output and update for atomic system: '<Root>/POS_PID ' */
void pos_pid(const radar_sensor_T *rtu_radar_data, const target_point_T
             *rtu_target, uint8_T rtu_reset_signal, stable_T *rty_stable,
             body_vel_T *rty_body_vel, const ConstB_pos_pid_T *localC,
             DW_pos_pid_T *localDW, ZCE_pos_pid_T *localZCE)
{
  real_T tmp_5;
  int32_T k;
  int32_T tmp_0;
  int32_T tmp_1;
  int32_T tmp_2;
  real32_T absxk;
  real32_T error_idx_0;
  real32_T error_idx_1;
  real32_T raw;
  real32_T rtb_Subtract;
  real32_T rtb_UnitDelay;
  real32_T rtb_uDLookupTable;
  real32_T scale;
  real32_T t;
  real32_T tmp_3;
  real32_T tmp_4;
  uint32_T tmp;
  int16_T rtb_DataTypeConversion2[2];
  int16_T rtb_body_vel_yaw;
  int16_T rtb_body_vel_z;
  int16_T rtb_body_vel_z_a;
  boolean_T b_p;
  boolean_T exitg1;
  boolean_T p;

  /* SignalConversion generated from: '<S39>/ SFunction ' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   *  MATLAB Function: '<S4>/MATLAB Function'
   */
  rtb_DataTypeConversion2[0] = rtu_target->target_x;
  rtb_DataTypeConversion2[1] = rtu_target->target_y;

  /* MATLAB Function: '<S4>/MATLAB Function' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   *  SignalConversion generated from: '<S39>/ SFunction '
   */
  p = false;
  b_p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!(rtb_DataTypeConversion2[k] == localDW->last_target_point[k])) {
      b_p = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  if (b_p) {
    p = true;
  }

  if (!p) {
    scale = 1.29246971E-26F;
    localDW->start_point[0] = localDW->last_target_point[0];
    error_idx_1 = (real32_T)rtu_target->target_x - localDW->last_target_point[0];
    error_idx_0 = error_idx_1;
    absxk = fabsf(error_idx_1);
    if (absxk > 1.29246971E-26F) {
      rtb_UnitDelay = 1.0F;
      scale = absxk;
    } else {
      t = absxk / 1.29246971E-26F;
      rtb_UnitDelay = t * t;
    }

    localDW->start_point[1] = localDW->last_target_point[1];
    error_idx_1 = (real32_T)rtu_target->target_y - localDW->last_target_point[1];
    absxk = fabsf(error_idx_1);
    if (absxk > scale) {
      t = scale / absxk;
      rtb_UnitDelay = rtb_UnitDelay * t * t + 1.0F;
      scale = absxk;
    } else {
      t = absxk / scale;
      rtb_UnitDelay += t * t;
    }

    rtb_UnitDelay = scale * sqrtf(rtb_UnitDelay);
    if (rtb_UnitDelay > 2.22044605E-16F) {
      localDW->theta_1_c = rt_atan2f_snf(error_idx_1, error_idx_0);
      localDW->modulus = error_idx_0 * error_idx_0 + error_idx_1 * error_idx_1;
      localDW->modulus = sqrtf(localDW->modulus);
    }

    localDW->last_target_point[0] = rtu_target->target_x;
    localDW->last_target_point[1] = rtu_target->target_y;
  }

  error_idx_0 = (real32_T)rtu_radar_data->radar_posx - localDW->start_point[0];
  error_idx_1 = (real32_T)rtu_radar_data->radar_posy - localDW->start_point[1];
  scale = sqrtf(error_idx_0 * error_idx_0 + error_idx_1 * error_idx_1);
  if (scale < 2.22044605E-16F) {
    error_idx_0 = 0.0F;
    scale = 0.0F;
  } else {
    error_idx_1 = localDW->theta_1_c - rt_atan2f_snf(error_idx_1, error_idx_0);
    error_idx_0 = scale * cosf(error_idx_1);
    scale *= sinf(error_idx_1);
  }

  theta_1 = localDW->theta_1_c;

  /* Abs: '<S27>/Abs' incorporates:
   *  Abs: '<S25>/Abs'
   *  Abs: '<S26>/Abs'
   *  Constant: '<S3>/Constant8'
   *  Sum: '<S9>/Sum1'
   */
  raw = fabsf(0.0F - scale);

  /* Sum: '<S29>/Sum' incorporates:
   *  Constant: '<S26>/Constant1'
   *  Constant: '<S26>/Constant2'
   *  Constant: '<S26>/Constant3'
   *  Constant: '<S3>/Constant8'
   *  Constant: '<S9>/Constant2'
   *  Lookup_n-D: '<S26>/1-D Lookup Table'
   *  Product: '<S26>/Product'
   *  Product: '<S29>/Product'
   *  Sum: '<S9>/Sum'
   *  Sum: '<S9>/Sum1'
   *  UnitDelay: '<S9>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  error_idx_1 = (0.0F - scale) * (look1_iflf_linlcapw(raw, &pos_err_table[0],
    &ki_gain_table[0], 3U) * pos_pid_z_ki) * 0.01F + (localDW->UnitDelay_DSTATE
    - localDW->UnitDelay1_DSTATE);

  /* Delay: '<S31>/Delay2' incorporates:
   *  Delay: '<S17>/Delay'
   *  Delay: '<S17>/Delay2'
   *  Delay: '<S24>/Delay'
   *  Delay: '<S24>/Delay2'
   *  Delay: '<S31>/Delay'
   *  Delay: '<S38>/Delay'
   *  Delay: '<S38>/Delay2'
   */
  k = (rtu_reset_signal > 0);
  if ((((localZCE->Delay2_Reset_ZCE == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE != UNINITIALIZED_ZCSIG)) || (rtu_reset_signal
       != 0)) {
    localDW->Delay2_DSTATE = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE = (ZCSigState)(rtu_reset_signal > 0);

  /* Delay: '<S31>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE != UNINITIALIZED_ZCSIG)) || (rtu_reset_signal
       != 0)) {
    localDW->Delay_DSTATE = 0.0;
  }

  localZCE->Delay_Reset_ZCE = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S31>/Sum1' incorporates:
   *  Delay: '<S31>/Delay'
   *  Delay: '<S31>/Delay2'
   *  Gain: '<S31>/Gain'
   *  Sum: '<S31>/Sum'
   */
  localDW->Delay_DSTATE += (error_idx_1 + localDW->Delay2_DSTATE) * 0.005F;

  /* Saturate: '<S29>/Saturation' incorporates:
   *  Delay: '<S31>/Delay'
   */
  if (localDW->Delay_DSTATE > vel_intrgral_max) {
    tmp_5 = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE < vel_intrgral_min) {
    tmp_5 = vel_intrgral_min;
  } else {
    tmp_5 = localDW->Delay_DSTATE;
  }

  /* Sum: '<S9>/Add' incorporates:
   *  Abs: '<S27>/Abs'
   *  Constant: '<S25>/Constant1'
   *  Constant: '<S25>/Constant2'
   *  Constant: '<S25>/Constant4'
   *  Constant: '<S27>/Constant'
   *  Constant: '<S27>/Constant1'
   *  Constant: '<S27>/Constant2'
   *  Constant: '<S3>/Constant8'
   *  Gain: '<S28>/Gain'
   *  Lookup_n-D: '<S25>/1-D Lookup Table'
   *  Lookup_n-D: '<S27>/1-D Lookup Table'
   *  Memory: '<S28>/Memory'
   *  Product: '<S25>/Product'
   *  Product: '<S27>/Product'
   *  Product: '<S28>/Divide'
   *  Product: '<S30>/Product'
   *  Saturate: '<S29>/Saturation'
   *  Sum: '<S28>/Subtract'
   *  Sum: '<S9>/Sum1'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE = (look1_iflf_linlcapw(raw, &pos_err_table[0],
    &kp_gain_table[0], 3U) * pos_pid_z_kp * (0.0F - scale) + (real32_T)tmp_5) +
    (real32_T)((scale - localDW->Memory_PreviousInput) * -(look1_iflf_linlcapw
    (raw, &pos_err_table[0], &kd_gain_table[0], 3U) * 0.0) /
               0.0099999997764825821);

  /* Saturate: '<S9>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE > vel_out_max) {
    localDW->UnitDelay_DSTATE = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE < vel_out_min) {
    localDW->UnitDelay_DSTATE = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE = localDW->UnitDelay1_DSTATE;
  }

  /* End of Saturate: '<S9>/Saturation' */

  /* Sum: '<S7>/Sum1' incorporates:
   *  MATLAB Function: '<S4>/MATLAB Function'
   */
  t = localDW->modulus - error_idx_0;

  /* Abs: '<S13>/Abs' incorporates:
   *  Abs: '<S11>/Abs'
   *  Abs: '<S12>/Abs'
   */
  raw = fabsf(t);

  /* Sum: '<S15>/Sum' incorporates:
   *  Constant: '<S12>/Constant1'
   *  Constant: '<S12>/Constant2'
   *  Constant: '<S12>/Constant3'
   *  Constant: '<S7>/Constant2'
   *  Lookup_n-D: '<S12>/1-D Lookup Table'
   *  Product: '<S12>/Product'
   *  Product: '<S15>/Product'
   *  Sum: '<S7>/Sum'
   *  UnitDelay: '<S7>/Unit Delay'
   *  UnitDelay: '<S7>/Unit Delay1'
   */
  absxk = look1_iflf_linlcapw(raw, &pos_err_table[0], &ki_gain_table[0], 3U) *
    pos_pid_z_ki * t * 0.01F + (localDW->UnitDelay_DSTATE_m -
    localDW->UnitDelay1_DSTATE_g);

  /* Delay: '<S17>/Delay2' */
  if ((((localZCE->Delay2_Reset_ZCE_k == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE_k != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay2_DSTATE_a = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE_k = localZCE->Delay2_Reset_ZCE;

  /* Delay: '<S17>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE_m == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE_m != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay_DSTATE_j = 0.0;
  }

  localZCE->Delay_Reset_ZCE_m = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S17>/Sum1' incorporates:
   *  Delay: '<S17>/Delay'
   *  Delay: '<S17>/Delay2'
   *  Gain: '<S17>/Gain'
   *  Sum: '<S17>/Sum'
   */
  localDW->Delay_DSTATE_j += (absxk + localDW->Delay2_DSTATE_a) * 0.005F;

  /* Saturate: '<S15>/Saturation' incorporates:
   *  Delay: '<S17>/Delay'
   */
  if (localDW->Delay_DSTATE_j > vel_intrgral_max) {
    tmp_5 = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE_j < vel_intrgral_min) {
    tmp_5 = vel_intrgral_min;
  } else {
    tmp_5 = localDW->Delay_DSTATE_j;
  }

  /* Sum: '<S7>/Add' incorporates:
   *  Abs: '<S13>/Abs'
   *  Constant: '<S11>/Constant1'
   *  Constant: '<S11>/Constant2'
   *  Constant: '<S11>/Constant4'
   *  Constant: '<S13>/Constant'
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S13>/Constant2'
   *  Gain: '<S14>/Gain'
   *  Lookup_n-D: '<S11>/1-D Lookup Table'
   *  Lookup_n-D: '<S13>/1-D Lookup Table'
   *  Memory: '<S14>/Memory'
   *  Product: '<S11>/Product'
   *  Product: '<S13>/Product'
   *  Product: '<S14>/Divide'
   *  Product: '<S16>/Product'
   *  Saturate: '<S15>/Saturation'
   *  Sum: '<S14>/Subtract'
   *  UnitDelay: '<S7>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE_g = (look1_iflf_linlcapw(raw, &pos_err_table[0],
    &kp_gain_table[0], 3U) * pos_pid_z_kp * t + (real32_T)tmp_5) + (real32_T)
    ((error_idx_0 - localDW->Memory_PreviousInput_n) * -(look1_iflf_linlcapw(raw,
       &pos_err_table[0], &kd_gain_table[0], 3U) * 0.0) / 0.0099999997764825821);

  /* Saturate: '<S7>/Saturation' incorporates:
   *  UnitDelay: '<S7>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE_g > vel_out_max) {
    localDW->UnitDelay_DSTATE_m = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_g < vel_out_min) {
    localDW->UnitDelay_DSTATE_m = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE_m = localDW->UnitDelay1_DSTATE_g;
  }

  /* End of Saturate: '<S7>/Saturation' */

  /* SignalConversion: '<S3>/Signal Conversion' incorporates:
   *  UnitDelay: '<S7>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  vel[0] = localDW->UnitDelay_DSTATE;
  vel[1] = localDW->UnitDelay_DSTATE_m;

  /* MATLAB Function: '<S3>/MATLAB Function1' */
  t = sinf(1.57079637F - theta_1);
  rtb_UnitDelay = cosf(1.57079637F - theta_1);
  world_vel[0] = rtb_UnitDelay * vel[0] + t * vel[1];
  world_vel[1] = -t * vel[0] + rtb_UnitDelay * vel[1];

  /* DataTypeConversion: '<S3>/Data Type Conversion2' incorporates:
   *  MATLAB Function: '<S3>/MATLAB Function2'
   *  SignalConversion generated from: '<S6>/ SFunction '
   */
  tmp_4 = floorf(((1.0F - rtu_radar_data->qy * rtu_radar_data->qy * 2.0F) -
                  rtu_radar_data->qz * rtu_radar_data->qz * 2.0F) * world_vel[0]
                 + (2.0F * rtu_radar_data->qx * rtu_radar_data->qy + 2.0F *
                    rtu_radar_data->qw * rtu_radar_data->qz) * world_vel[1]);
  if (rtIsNaNF(tmp_4) || rtIsInfF(tmp_4)) {
    tmp_4 = 0.0F;
  } else {
    tmp_4 = fmodf(tmp_4, 65536.0F);
  }

  tmp_3 = floorf(((1.0F - rtu_radar_data->qx * rtu_radar_data->qx * 2.0F) -
                  rtu_radar_data->qz * rtu_radar_data->qz * 2.0F) * world_vel[1]
                 + (2.0F * rtu_radar_data->qx * rtu_radar_data->qy - 2.0F *
                    rtu_radar_data->qw * rtu_radar_data->qz) * world_vel[0]);
  if (rtIsNaNF(tmp_3) || rtIsInfF(tmp_3)) {
    tmp_3 = 0.0F;
  } else {
    tmp_3 = fmodf(tmp_3, 65536.0F);
  }

  /* Sum: '<S8>/Sum1' */
  rtb_body_vel_yaw = (int16_T)(rtu_target->target_z - rtu_radar_data->radar_posz);

  /* Abs: '<S20>/Abs' */
  if (rtb_body_vel_yaw < 0) {
    /* Abs: '<S19>/Abs' incorporates:
     *  Abs: '<S18>/Abs'
     */
    rtb_body_vel_z_a = (int16_T)-rtb_body_vel_yaw;
  } else {
    /* Abs: '<S19>/Abs' incorporates:
     *  Abs: '<S18>/Abs'
     */
    rtb_body_vel_z_a = rtb_body_vel_yaw;
  }

  /* Sum: '<S22>/Sum' incorporates:
   *  Constant: '<S19>/Constant1'
   *  Constant: '<S19>/Constant2'
   *  Constant: '<S19>/Constant3'
   *  Constant: '<S8>/Constant2'
   *  Lookup_n-D: '<S19>/1-D Lookup Table'
   *  Product: '<S19>/Product'
   *  Product: '<S22>/Product'
   *  Sum: '<S8>/Sum'
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  rtb_UnitDelay = (real32_T)look1_is16bflftfIs16_linlcapw(rtb_body_vel_z_a,
    &pos_err_table[0], &ki_gain_table[0], 3U) * pos_pid_z_ki * (real32_T)
    rtb_body_vel_yaw * 0.01F + (localDW->UnitDelay_DSTATE_d -
    localDW->UnitDelay1_DSTATE_d);

  /* Delay: '<S24>/Delay2' */
  if ((((localZCE->Delay2_Reset_ZCE_a == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE_a != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay2_DSTATE_i = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE_a = localZCE->Delay2_Reset_ZCE;

  /* Delay: '<S24>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE_j == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE_j != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay_DSTATE_b = 0.0;
  }

  localZCE->Delay_Reset_ZCE_j = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S24>/Sum1' incorporates:
   *  Delay: '<S24>/Delay'
   *  Delay: '<S24>/Delay2'
   *  Gain: '<S24>/Gain'
   *  Sum: '<S24>/Sum'
   */
  localDW->Delay_DSTATE_b += (rtb_UnitDelay + localDW->Delay2_DSTATE_i) * 0.005F;

  /* Saturate: '<S22>/Saturation' incorporates:
   *  Delay: '<S24>/Delay'
   */
  if (localDW->Delay_DSTATE_b > vel_intrgral_max) {
    tmp_5 = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE_b < vel_intrgral_min) {
    tmp_5 = vel_intrgral_min;
  } else {
    tmp_5 = localDW->Delay_DSTATE_b;
  }

  /* Sum: '<S8>/Add' incorporates:
   *  Abs: '<S20>/Abs'
   *  Constant: '<S20>/Constant'
   *  Constant: '<S20>/Constant1'
   *  Constant: '<S20>/Constant2'
   *  Lookup_n-D: '<S20>/1-D Lookup Table'
   *  Product: '<S20>/Product'
   *  Product: '<S23>/Product'
   *  Saturate: '<S22>/Saturation'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE_d = (real32_T)look1_is16bflftfIs16_linlcapw
    (rtb_body_vel_z_a, &pos_err_table[0], &kp_gain_table[0], 3U) * pos_pid_z_kp *
    (real32_T)rtb_body_vel_yaw + (real32_T)tmp_5;

  /* Saturate: '<S8>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE_d > vel_out_max) {
    localDW->UnitDelay_DSTATE_d = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_d < vel_out_min) {
    localDW->UnitDelay_DSTATE_d = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE_d = localDW->UnitDelay1_DSTATE_d;
  }

  /* End of Saturate: '<S8>/Saturation' */

  /* MATLAB Function: '<S4>/MATLAB Function4' incorporates:
   *  SignalConversion generated from: '<S41>/ SFunction '
   */
  raw = (real32_T)rtu_target->target_yaw - rt_atan2f_snf((rtu_radar_data->qw *
    rtu_radar_data->qz + rtu_radar_data->qx * rtu_radar_data->qy) * 2.0F, 1.0F -
    (rtu_radar_data->qy * rtu_radar_data->qy + rtu_radar_data->qz *
     rtu_radar_data->qz) * 2.0F) * 57.2957802F;
  if (raw > 180.0F) {
    raw -= 360.0F;
  } else if (raw < -180.0F) {
    raw += 360.0F;
  }

  /* End of MATLAB Function: '<S4>/MATLAB Function4' */

  /* Abs: '<S34>/Abs' incorporates:
   *  Abs: '<S32>/Abs'
   *  Abs: '<S33>/Abs'
   *  Constant: '<S3>/Constant12'
   *  Gain: '<S3>/Gain'
   *  Sum: '<S10>/Sum1'
   */
  rtb_uDLookupTable = fabsf(0.0F - (-raw));

  /* Lookup_n-D: '<S34>/1-D Lookup Table' incorporates:
   *  Abs: '<S34>/Abs'
   *  Constant: '<S34>/Constant1'
   *  Constant: '<S34>/Constant2'
   */
  t = look1_iflf_linlcapw(rtb_uDLookupTable, drone_algorithm_ConstP.pooled4,
    &kp_gain_table[0], 3U);

  /* Lookup_n-D: '<S33>/1-D Lookup Table' incorporates:
   *  Constant: '<S33>/Constant1'
   *  Constant: '<S33>/Constant2'
   */
  rtb_Subtract = look1_iflf_linlcapw(rtb_uDLookupTable,
    drone_algorithm_ConstP.pooled4, &ki_gain_table[0], 3U);

  /* Sum: '<S36>/Sum' incorporates:
   *  Constant: '<S10>/Constant2'
   *  Constant: '<S33>/Constant3'
   *  Constant: '<S3>/Constant12'
   *  Gain: '<S3>/Gain'
   *  Product: '<S33>/Product'
   *  Product: '<S36>/Product'
   *  Sum: '<S10>/Sum'
   *  Sum: '<S10>/Sum1'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S10>/Unit Delay1'
   */
  rtb_Subtract = (0.0F - (-raw)) * (rtb_Subtract * pos_yaw_ki) * 0.01F +
    (localDW->UnitDelay_DSTATE_g - localDW->UnitDelay1_DSTATE_g3);

  /* Delay: '<S38>/Delay2' */
  if ((((localZCE->Delay2_Reset_ZCE_i == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE_i != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay2_DSTATE_c = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE_i = localZCE->Delay2_Reset_ZCE;

  /* Delay: '<S38>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE_f == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE_f != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay_DSTATE_bf = 0.0;
  }

  localZCE->Delay_Reset_ZCE_f = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S38>/Sum1' incorporates:
   *  Delay: '<S38>/Delay'
   *  Delay: '<S38>/Delay2'
   *  Gain: '<S38>/Gain'
   *  Sum: '<S38>/Sum'
   */
  localDW->Delay_DSTATE_bf += (rtb_Subtract + localDW->Delay2_DSTATE_c) * 0.005F;

  /* Lookup_n-D: '<S32>/1-D Lookup Table' incorporates:
   *  Constant: '<S32>/Constant1'
   *  Constant: '<S32>/Constant2'
   */
  rtb_uDLookupTable = look1_iflf_linlcapw(rtb_uDLookupTable,
    drone_algorithm_ConstP.pooled4, &kd_gain_table[0], 3U);

  /* Saturate: '<S36>/Saturation' incorporates:
   *  Delay: '<S38>/Delay'
   */
  if (localDW->Delay_DSTATE_bf > 4.0) {
    tmp_5 = 4.0;
  } else if (localDW->Delay_DSTATE_bf < -4.0) {
    tmp_5 = -4.0;
  } else {
    tmp_5 = localDW->Delay_DSTATE_bf;
  }

  /* Sum: '<S10>/Add' incorporates:
   *  Constant: '<S32>/Constant4'
   *  Constant: '<S34>/Constant'
   *  Constant: '<S3>/Constant12'
   *  Gain: '<S35>/Gain'
   *  Gain: '<S3>/Gain'
   *  Memory: '<S35>/Memory'
   *  Product: '<S32>/Product'
   *  Product: '<S34>/Product'
   *  Product: '<S35>/Divide'
   *  Product: '<S37>/Product'
   *  Saturate: '<S36>/Saturation'
   *  Sum: '<S10>/Sum1'
   *  Sum: '<S35>/Subtract'
   */
  localDW->UnitDelay1_DSTATE_g3 = (t * pos_yaw_kp * (0.0F - (-raw)) + (real32_T)
    tmp_5) + (real32_T)((-raw - localDW->Memory_PreviousInput_nu) *
                        -(rtb_uDLookupTable * 0.0) / 0.0099999997764825821);

  /* Saturate: '<S10>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_g3 > vel_out_max) {
    /* Saturate: '<S10>/Saturation' */
    localDW->UnitDelay_DSTATE_g = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_g3 < vel_out_min) {
    /* Saturate: '<S10>/Saturation' */
    localDW->UnitDelay_DSTATE_g = vel_out_min;
  } else {
    /* Saturate: '<S10>/Saturation' */
    localDW->UnitDelay_DSTATE_g = localDW->UnitDelay1_DSTATE_g3;
  }

  /* End of Saturate: '<S10>/Saturation' */

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   */
  rty_body_vel->body_vel_x = (int16_T)(tmp_4 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_4 : (int32_T)(int16_T)(uint16_T)tmp_4);
  rty_body_vel->body_vel_y = (int16_T)(tmp_3 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_3 : (int32_T)(int16_T)(uint16_T)tmp_3);

  /* DataTypeConversion: '<S3>/Data Type Conversion1' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  tmp_4 = floorf(localDW->UnitDelay_DSTATE_d);
  if (rtIsNaNF(tmp_4) || rtIsInfF(tmp_4)) {
    tmp_4 = 0.0F;
  } else {
    tmp_4 = fmodf(tmp_4, 65536.0F);
  }

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion1'
   */
  rty_body_vel->body_vel_z = (int16_T)(tmp_4 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_4 : (int32_T)(int16_T)(uint16_T)tmp_4);

  /* DataTypeConversion: '<S3>/Data Type Conversion3' */
  tmp_4 = floorf(localDW->UnitDelay_DSTATE_g);
  if (rtIsNaNF(tmp_4) || rtIsInfF(tmp_4)) {
    tmp_4 = 0.0F;
  } else {
    tmp_4 = fmodf(tmp_4, 65536.0F);
  }

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion3'
   */
  rty_body_vel->body_vel_yaw = (int16_T)(tmp_4 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_4 : (int32_T)(int16_T)(uint16_T)tmp_4);

  /* MATLAB Function: '<S4>/MATLAB Function3' incorporates:
   *  SignalConversion generated from: '<S40>/ SFunction '
   */
  k = rtu_radar_data->radar_posx - rtu_target->target_x;
  if (k > 32767) {
    k = 32767;
  } else if (k < -32768) {
    k = -32768;
  }

  tmp_2 = rtu_radar_data->radar_posy - rtu_target->target_y;
  if (tmp_2 > 32767) {
    tmp_2 = 32767;
  } else if (tmp_2 < -32768) {
    tmp_2 = -32768;
  }

  tmp_1 = rtu_radar_data->radar_posz - rtu_target->target_z;
  if (tmp_1 > 32767) {
    tmp_1 = 32767;
  } else if (tmp_1 < -32768) {
    tmp_1 = -32768;
  }

  if (k < 0) {
    tmp_0 = -k;
    if (-k > 32767) {
      tmp_0 = 32767;
    }

    rtb_body_vel_yaw = (int16_T)tmp_0;
  } else {
    rtb_body_vel_yaw = (int16_T)k;
  }

  if (tmp_2 < 0) {
    k = -tmp_2;
    if (-tmp_2 > 32767) {
      k = 32767;
    }

    rtb_body_vel_z = (int16_T)k;
  } else {
    rtb_body_vel_z = (int16_T)tmp_2;
  }

  if (tmp_1 < 0) {
    k = -tmp_1;
    if (-tmp_1 > 32767) {
      k = 32767;
    }

    rtb_body_vel_z_a = (int16_T)k;
  } else {
    rtb_body_vel_z_a = (int16_T)tmp_1;
  }

  if (sqrtf((real32_T)rtb_body_vel_yaw * (real32_T)rtb_body_vel_yaw + (real32_T)
            rtb_body_vel_z * (real32_T)rtb_body_vel_z) < 5.0F) {
    tmp = localDW->center_stable_cnt + 1U;
    if (localDW->center_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->center_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->center_stable_cnt = 0U;
  }

  if (rtb_body_vel_z_a < 5) {
    tmp = localDW->alt_stable_cnt + 1U;
    if (localDW->alt_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->alt_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->alt_stable_cnt = 0U;
  }

  if (raw < 5.0F) {
    tmp = localDW->yaw_stable_cnt + 1U;
    if (localDW->yaw_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->yaw_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->yaw_stable_cnt = 0U;
  }

  /* BusCreator: '<S4>/Bus Creator' incorporates:
   *  MATLAB Function: '<S4>/MATLAB Function3'
   *  Switch: '<S4>/Switch'
   */
  rty_stable->center_stable = (localDW->center_stable_cnt >= localC->Switch[0]);
  rty_stable->alt_stable = (localDW->alt_stable_cnt >= localC->Switch[1]);
  rty_stable->yaw_stable = (localDW->yaw_stable_cnt >= localC->Switch[2]);

  /* Update for Delay: '<S31>/Delay2' */
  localDW->Delay2_DSTATE = error_idx_1;

  /* Update for Memory: '<S28>/Memory' */
  localDW->Memory_PreviousInput = scale;

  /* Update for Delay: '<S17>/Delay2' */
  localDW->Delay2_DSTATE_a = absxk;

  /* Update for Memory: '<S14>/Memory' */
  localDW->Memory_PreviousInput_n = error_idx_0;

  /* Update for Delay: '<S24>/Delay2' */
  localDW->Delay2_DSTATE_i = rtb_UnitDelay;

  /* Update for Memory: '<S21>/Memory' */
  localDW->Memory_PreviousInput_m = rtu_radar_data->radar_posz;

  /* Update for Delay: '<S38>/Delay2' */
  localDW->Delay2_DSTATE_c = rtb_Subtract;

  /* Update for Memory: '<S35>/Memory' incorporates:
   *  Gain: '<S3>/Gain'
   */
  localDW->Memory_PreviousInput_nu = -raw;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
