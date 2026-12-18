/*
 * File: pos_pid.c
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.70
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Fri Dec 18 19:16:05 2026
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
  int32_T k;
  int32_T tmp_1;
  int32_T tmp_2;
  int32_T tmp_3;
  int32_T tmp_4;
  real32_T absxk;
  real32_T error_idx_0;
  real32_T error_idx_1;
  real32_T rtb_Saturation;
  real32_T rtb_Saturation_a;
  real32_T rtb_Saturation_e;
  real32_T rtb_Saturation_hm_tmp;
  real32_T rtb_z_ki_error_with_e;
  real32_T scale;
  real32_T t;
  real32_T tmp;
  real32_T tmp_5;
  uint32_T tmp_0;
  int16_T rtb_DataTypeConversion2[2];
  int16_T rtb_body_vel_yaw;
  int16_T rtb_body_vel_z;
  int16_T y_idx_1;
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
      rtb_Saturation_e = 1.0F;
      scale = absxk;
    } else {
      t = absxk / 1.29246971E-26F;
      rtb_Saturation_e = t * t;
    }

    localDW->start_point[1] = localDW->last_target_point[1];
    error_idx_1 = (real32_T)rtu_target->target_y - localDW->last_target_point[1];
    absxk = fabsf(error_idx_1);
    if (absxk > scale) {
      t = scale / absxk;
      rtb_Saturation_e = rtb_Saturation_e * t * t + 1.0F;
      scale = absxk;
    } else {
      t = absxk / scale;
      rtb_Saturation_e += t * t;
    }

    rtb_Saturation_e = scale * sqrtf(rtb_Saturation_e);
    if (rtb_Saturation_e > 2.22044605E-16F) {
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
  absxk = fabsf(0.0F - scale);

  /* Lookup_n-D: '<S27>/1-D Lookup Table' incorporates:
   *  Abs: '<S27>/Abs'
   *  Constant: '<S27>/Constant1'
   *  Constant: '<S27>/Constant2'
   */
  rtb_Saturation_e = look1_iflf_linlcapw(absxk, &pos_err_table[0],
    &kp_gain_table[0], 3U);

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
  error_idx_1 = (0.0F - scale) * (look1_iflf_linlcapw(absxk, &pos_err_table[0],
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
    localDW->Delay_DSTATE = 0.0F;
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
    localDW->UnitDelay_DSTATE = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE < vel_intrgral_min) {
    localDW->UnitDelay_DSTATE = vel_intrgral_min;
  } else {
    localDW->UnitDelay_DSTATE = localDW->Delay_DSTATE;
  }

  /* End of Saturate: '<S29>/Saturation' */

  /* Lookup_n-D: '<S25>/1-D Lookup Table' incorporates:
   *  Constant: '<S25>/Constant1'
   *  Constant: '<S25>/Constant2'
   */
  absxk = look1_iflf_linlcapw(absxk, &pos_err_table[0], &kd_gain_table[0], 3U);

  /* Product: '<S30>/Product' incorporates:
   *  Constant: '<S27>/Constant'
   *  Constant: '<S3>/Constant8'
   *  Product: '<S27>/Product'
   *  Sum: '<S9>/Sum1'
   */
  rtb_Saturation_a = rtb_Saturation_e * pos_pid_z_kp * (0.0F - scale);

  /* Saturate: '<S30>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Sum: '<S9>/Add' incorporates:
   *  Constant: '<S25>/Constant4'
   *  Constant: '<S9>/Constant2'
   *  Gain: '<S28>/Gain'
   *  Memory: '<S28>/Memory'
   *  Product: '<S25>/Product'
   *  Product: '<S28>/Divide'
   *  Saturate: '<S30>/Saturation'
   *  Sum: '<S28>/Subtract'
   *  UnitDelay: '<S9>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE = (scale - localDW->Memory_PreviousInput) * -(absxk
    * 0.0F) / 0.01F + (rtb_Saturation_a + localDW->UnitDelay_DSTATE);

  /* Saturate: '<S9>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE > vel_out_max) {
    rtb_Saturation = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE < vel_out_min) {
    rtb_Saturation = vel_out_min;
  } else {
    rtb_Saturation = localDW->UnitDelay1_DSTATE;
  }

  /* End of Saturate: '<S9>/Saturation' */

  /* Sum: '<S7>/Sum1' incorporates:
   *  MATLAB Function: '<S4>/MATLAB Function'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->modulus - error_idx_0;

  /* Abs: '<S13>/Abs' incorporates:
   *  Abs: '<S12>/Abs'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_hm_tmp = fabsf(localDW->UnitDelay_DSTATE);

  /* Product: '<S16>/Product' incorporates:
   *  Abs: '<S13>/Abs'
   *  Constant: '<S13>/Constant'
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S13>/Constant2'
   *  Lookup_n-D: '<S13>/1-D Lookup Table'
   *  Product: '<S13>/Product'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_a = look1_iflf_linlcapw(rtb_Saturation_hm_tmp, &pos_err_table[0],
    &kp_gain_table[0], 3U) * pos_pid_z_kp * localDW->UnitDelay_DSTATE;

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
   *  UnitDelay: '<S9>/Unit Delay'
   */
  absxk = look1_iflf_linlcapw(rtb_Saturation_hm_tmp, &pos_err_table[0],
    &ki_gain_table[0], 3U) * pos_pid_z_ki * localDW->UnitDelay_DSTATE * 0.01F +
    (localDW->UnitDelay_DSTATE_m - localDW->UnitDelay1_DSTATE_g);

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
    localDW->Delay_DSTATE_j = 0.0F;
  }

  localZCE->Delay_Reset_ZCE_m = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S17>/Sum1' incorporates:
   *  Delay: '<S17>/Delay'
   *  Delay: '<S17>/Delay2'
   *  Gain: '<S17>/Gain'
   *  Sum: '<S17>/Sum'
   */
  localDW->Delay_DSTATE_j += (absxk + localDW->Delay2_DSTATE_a) * 0.005F;

  /* Abs: '<S11>/Abs' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = rtb_Saturation_hm_tmp;

  /* Lookup_n-D: '<S11>/1-D Lookup Table' incorporates:
   *  Constant: '<S11>/Constant1'
   *  Constant: '<S11>/Constant2'
   *  Lookup_n-D: '<S32>/1-D Lookup Table'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = look1_iflf_linlcapw(localDW->UnitDelay_DSTATE,
    &pos_err_table[0], &kd_gain_table[0], 3U);

  /* Saturate: '<S16>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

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
   *  Constant: '<S11>/Constant4'
   *  Constant: '<S7>/Constant2'
   *  Gain: '<S14>/Gain'
   *  Memory: '<S14>/Memory'
   *  Product: '<S11>/Product'
   *  Product: '<S14>/Divide'
   *  Saturate: '<S15>/Saturation'
   *  Saturate: '<S16>/Saturation'
   *  Sum: '<S14>/Subtract'
   *  UnitDelay: '<S7>/Unit Delay1'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_g = (error_idx_0 - localDW->Memory_PreviousInput_n)
    * -(localDW->UnitDelay_DSTATE * 0.0F) / 0.01F + (rtb_Saturation_a + tmp_5);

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
   */
  vel[0] = rtb_Saturation;
  vel[1] = localDW->UnitDelay_DSTATE_m;

  /* MATLAB Function: '<S4>/MATLAB Function4' incorporates:
   *  SignalConversion generated from: '<S41>/ SFunction '
   */
  t = (real32_T)rtu_target->target_yaw - rt_atan2f_snf((rtu_radar_data->qw *
    rtu_radar_data->qz + rtu_radar_data->qx * rtu_radar_data->qy) * 2.0F, 1.0F -
    (rtu_radar_data->qy * rtu_radar_data->qy + rtu_radar_data->qz *
     rtu_radar_data->qz) * 2.0F) * 57.2957802F;
  if (t > 180.0F) {
    t -= 360.0F;
  } else if (t < -180.0F) {
    t += 360.0F;
  }

  /* End of MATLAB Function: '<S4>/MATLAB Function4' */

  /* MATLAB Function: '<S4>/MATLAB Function3' incorporates:
   *  SignalConversion generated from: '<S40>/ SFunction '
   */
  tmp_4 = rtu_radar_data->radar_posx - rtu_target->target_x;
  if (tmp_4 > 32767) {
    tmp_4 = 32767;
  } else if (tmp_4 < -32768) {
    tmp_4 = -32768;
  }

  tmp_3 = rtu_radar_data->radar_posy - rtu_target->target_y;
  if (tmp_3 > 32767) {
    tmp_3 = 32767;
  } else if (tmp_3 < -32768) {
    tmp_3 = -32768;
  }

  tmp_2 = rtu_radar_data->radar_posz - rtu_target->target_z;
  if (tmp_2 > 32767) {
    tmp_2 = 32767;
  } else if (tmp_2 < -32768) {
    tmp_2 = -32768;
  }

  if (tmp_4 < 0) {
    tmp_1 = -tmp_4;
    if (-tmp_4 > 32767) {
      tmp_1 = 32767;
    }

    rtb_body_vel_yaw = (int16_T)tmp_1;
  } else {
    rtb_body_vel_yaw = (int16_T)tmp_4;
  }

  if (tmp_3 < 0) {
    tmp_4 = -tmp_3;
    if (-tmp_3 > 32767) {
      tmp_4 = 32767;
    }

    y_idx_1 = (int16_T)tmp_4;
  } else {
    y_idx_1 = (int16_T)tmp_3;
  }

  if (tmp_2 < 0) {
    tmp_4 = -tmp_2;
    if (-tmp_2 > 32767) {
      tmp_4 = 32767;
    }

    rtb_body_vel_z = (int16_T)tmp_4;
  } else {
    rtb_body_vel_z = (int16_T)tmp_2;
  }

  lenght_err = sqrtf((real32_T)rtb_body_vel_yaw * (real32_T)rtb_body_vel_yaw +
                     (real32_T)y_idx_1 * (real32_T)y_idx_1);
  if (lenght_err < 10.0F) {
    tmp_0 = localDW->center_stable_cnt + 1U;
    if (localDW->center_stable_cnt + 1U > 255U) {
      tmp_0 = 255U;
    }

    localDW->center_stable_cnt = (uint8_T)tmp_0;
  } else {
    localDW->center_stable_cnt = 0U;
  }

  if (rtb_body_vel_z < 5) {
    tmp_0 = localDW->alt_stable_cnt + 1U;
    if (localDW->alt_stable_cnt + 1U > 255U) {
      tmp_0 = 255U;
    }

    localDW->alt_stable_cnt = (uint8_T)tmp_0;
  } else {
    localDW->alt_stable_cnt = 0U;
  }

  if (fabsf(t) < 5.0F) {
    tmp_0 = localDW->yaw_stable_cnt + 1U;
    if (localDW->yaw_stable_cnt + 1U > 255U) {
      tmp_0 = 255U;
    }

    localDW->yaw_stable_cnt = (uint8_T)tmp_0;
  } else {
    localDW->yaw_stable_cnt = 0U;
  }

  /* MATLAB Function: '<S3>/MATLAB Function1' incorporates:
   *  Sum: '<S4>/Add'
   */
  rtb_Saturation_e = sinf(1.57079637F - theta_1);
  rtb_z_ki_error_with_e = cosf(1.57079637F - theta_1);
  world_vel[0] = rtb_z_ki_error_with_e * vel[0] + rtb_Saturation_e * vel[1];
  world_vel[1] = -rtb_Saturation_e * vel[0] + rtb_z_ki_error_with_e * vel[1];

  /* DataTypeConversion: '<S3>/Data Type Conversion2' incorporates:
   *  MATLAB Function: '<S3>/MATLAB Function2'
   *  SignalConversion generated from: '<S6>/ SFunction '
   */
  tmp_5 = floorf(((1.0F - rtu_radar_data->qy * rtu_radar_data->qy * 2.0F) -
                  rtu_radar_data->qz * rtu_radar_data->qz * 2.0F) * world_vel[0]
                 + (2.0F * rtu_radar_data->qx * rtu_radar_data->qy + 2.0F *
                    rtu_radar_data->qw * rtu_radar_data->qz) * world_vel[1]);
  if (rtIsNaNF(tmp_5) || rtIsInfF(tmp_5)) {
    tmp_5 = 0.0F;
  } else {
    tmp_5 = fmodf(tmp_5, 65536.0F);
  }

  tmp = floorf(((1.0F - rtu_radar_data->qx * rtu_radar_data->qx * 2.0F) -
                rtu_radar_data->qz * rtu_radar_data->qz * 2.0F) * world_vel[1] +
               (2.0F * rtu_radar_data->qx * rtu_radar_data->qy - 2.0F *
                rtu_radar_data->qw * rtu_radar_data->qz) * world_vel[0]);
  if (rtIsNaNF(tmp) || rtIsInfF(tmp)) {
    tmp = 0.0F;
  } else {
    tmp = fmodf(tmp, 65536.0F);
  }

  /* Sum: '<S8>/Sum1' */
  rtb_body_vel_yaw = (int16_T)(rtu_target->target_z - rtu_radar_data->radar_posz);

  /* Abs: '<S20>/Abs' */
  if (rtb_body_vel_yaw < 0) {
    /* Abs: '<S19>/Abs' incorporates:
     *  Abs: '<S18>/Abs'
     */
    y_idx_1 = (int16_T)-rtb_body_vel_yaw;
  } else {
    /* Abs: '<S19>/Abs' incorporates:
     *  Abs: '<S18>/Abs'
     */
    y_idx_1 = rtb_body_vel_yaw;
  }

  /* Product: '<S20>/Product' incorporates:
   *  Abs: '<S20>/Abs'
   *  Constant: '<S20>/Constant'
   *  Constant: '<S20>/Constant1'
   *  Constant: '<S20>/Constant2'
   *  Lookup_n-D: '<S20>/1-D Lookup Table'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = (real32_T)look1_is16bflftfIs16_linlcapw(y_idx_1,
    &pos_err_table[0], &kp_gain_table[0], 3U) * pos_pid_z_kp;

  /* Product: '<S23>/Product' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_a = localDW->UnitDelay_DSTATE * (real32_T)rtb_body_vel_yaw;

  /* Product: '<S19>/Product' incorporates:
   *  Constant: '<S19>/Constant1'
   *  Constant: '<S19>/Constant2'
   *  Constant: '<S19>/Constant3'
   *  Lookup_n-D: '<S19>/1-D Lookup Table'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = (real32_T)look1_is16bflftfIs16_linlcapw(y_idx_1,
    &pos_err_table[0], &ki_gain_table[0], 3U) * pos_pid_z_ki;

  /* Product: '<S22>/Product' incorporates:
   *  Constant: '<S8>/Constant2'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_e = (real32_T)rtb_body_vel_yaw * localDW->UnitDelay_DSTATE *
    0.01F;

  /* UnitDelay: '<S8>/Unit Delay1' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->UnitDelay1_DSTATE_d;

  /* Sum: '<S22>/Sum' incorporates:
   *  Sum: '<S8>/Sum2'
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_z_ki_error_with_e = (localDW->UnitDelay_DSTATE_d -
    localDW->UnitDelay_DSTATE) + rtb_Saturation_e;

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
    localDW->Delay_DSTATE_b = 0.0F;
  }

  localZCE->Delay_Reset_ZCE_j = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S24>/Sum1' incorporates:
   *  Delay: '<S24>/Delay'
   *  Delay: '<S24>/Delay2'
   *  Gain: '<S24>/Gain'
   *  Sum: '<S24>/Sum'
   */
  localDW->Delay_DSTATE_b += (rtb_z_ki_error_with_e + localDW->Delay2_DSTATE_i) *
    0.005F;

  /* Saturate: '<S22>/Saturation' incorporates:
   *  Delay: '<S24>/Delay'
   */
  if (localDW->Delay_DSTATE_b > vel_intrgral_max) {
    localDW->UnitDelay_DSTATE = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE_b < vel_intrgral_min) {
    localDW->UnitDelay_DSTATE = vel_intrgral_min;
  } else {
    localDW->UnitDelay_DSTATE = localDW->Delay_DSTATE_b;
  }

  /* End of Saturate: '<S22>/Saturation' */

  /* Saturate: '<S23>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Sum: '<S8>/Add' incorporates:
   *  Saturate: '<S23>/Saturation'
   *  UnitDelay: '<S8>/Unit Delay1'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_d = rtb_Saturation_a + localDW->UnitDelay_DSTATE;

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

  /* Sum: '<S10>/Sum1' incorporates:
   *  Constant: '<S3>/Constant12'
   *  Gain: '<S3>/Gain'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = 0.0F - (-t);

  /* Abs: '<S34>/Abs' incorporates:
   *  Abs: '<S33>/Abs'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_hm_tmp = fabsf(localDW->UnitDelay_DSTATE);

  /* Lookup_n-D: '<S34>/1-D Lookup Table' incorporates:
   *  Abs: '<S34>/Abs'
   *  Constant: '<S34>/Constant1'
   *  Constant: '<S34>/Constant2'
   */
  rtb_Saturation_a = look1_iflf_linlcapw(rtb_Saturation_hm_tmp,
    drone_algorithm_ConstP.pooled2, &kp_gain_table[0], 3U);

  /* Product: '<S37>/Product' incorporates:
   *  Constant: '<S34>/Constant'
   *  Product: '<S34>/Product'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_a = rtb_Saturation_a * pos_yaw_kp * localDW->UnitDelay_DSTATE;

  /* Lookup_n-D: '<S33>/1-D Lookup Table' incorporates:
   *  Constant: '<S33>/Constant1'
   *  Constant: '<S33>/Constant2'
   */
  rtb_Saturation_e = look1_iflf_linlcapw(rtb_Saturation_hm_tmp,
    drone_algorithm_ConstP.pooled2, &ki_gain_table[0], 3U);

  /* Sum: '<S36>/Sum' incorporates:
   *  Constant: '<S10>/Constant2'
   *  Constant: '<S33>/Constant3'
   *  Product: '<S33>/Product'
   *  Product: '<S36>/Product'
   *  Sum: '<S10>/Sum'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S10>/Unit Delay1'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Saturation_e = rtb_Saturation_e * pos_yaw_ki * localDW->UnitDelay_DSTATE *
    0.01F + (localDW->UnitDelay_DSTATE_g - localDW->UnitDelay1_DSTATE_g3);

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
    localDW->Delay_DSTATE_bf = 0.0F;
  }

  localZCE->Delay_Reset_ZCE_f = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S38>/Sum1' incorporates:
   *  Delay: '<S38>/Delay'
   *  Delay: '<S38>/Delay2'
   *  Gain: '<S38>/Gain'
   *  Sum: '<S38>/Sum'
   */
  localDW->Delay_DSTATE_bf += (rtb_Saturation_e + localDW->Delay2_DSTATE_c) *
    0.005F;

  /* Abs: '<S32>/Abs' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = rtb_Saturation_hm_tmp;

  /* Lookup_n-D: '<S32>/1-D Lookup Table' incorporates:
   *  Constant: '<S32>/Constant1'
   *  Constant: '<S32>/Constant2'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = look1_iflf_linlcapw(localDW->UnitDelay_DSTATE,
    drone_algorithm_ConstP.pooled2, &kd_gain_table[0], 3U);

  /* Saturate: '<S37>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Saturate: '<S36>/Saturation' incorporates:
   *  Delay: '<S38>/Delay'
   */
  if (localDW->Delay_DSTATE_bf > 4.0F) {
    rtb_Saturation_hm_tmp = 4.0F;
  } else if (localDW->Delay_DSTATE_bf < -4.0F) {
    rtb_Saturation_hm_tmp = -4.0F;
  } else {
    rtb_Saturation_hm_tmp = localDW->Delay_DSTATE_bf;
  }

  /* Sum: '<S10>/Add' incorporates:
   *  Constant: '<S10>/Constant2'
   *  Constant: '<S32>/Constant4'
   *  Gain: '<S35>/Gain'
   *  Gain: '<S3>/Gain'
   *  Memory: '<S35>/Memory'
   *  Product: '<S32>/Product'
   *  Product: '<S35>/Divide'
   *  Saturate: '<S36>/Saturation'
   *  Saturate: '<S37>/Saturation'
   *  Sum: '<S35>/Subtract'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_g3 = (-t - localDW->Memory_PreviousInput_nu) *
    -(localDW->UnitDelay_DSTATE * 0.0F) / 0.01F + (rtb_Saturation_a +
    rtb_Saturation_hm_tmp);

  /* Saturate: '<S10>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_g3 > vel_out_max) {
    localDW->UnitDelay_DSTATE_g = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_g3 < vel_out_min) {
    localDW->UnitDelay_DSTATE_g = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE_g = localDW->UnitDelay1_DSTATE_g3;
  }

  /* End of Saturate: '<S10>/Saturation' */

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   */
  rty_body_vel->body_vel_x = (int16_T)(tmp_5 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_5 : (int32_T)(int16_T)(uint16_T)tmp_5);
  rty_body_vel->body_vel_y = (int16_T)(tmp < 0.0F ? (int32_T)(int16_T)-(int16_T)
    (uint16_T)-tmp : (int32_T)(int16_T)(uint16_T)tmp);

  /* DataTypeConversion: '<S3>/Data Type Conversion1' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  tmp_5 = floorf(localDW->UnitDelay_DSTATE_d);
  if (rtIsNaNF(tmp_5) || rtIsInfF(tmp_5)) {
    tmp_5 = 0.0F;
  } else {
    tmp_5 = fmodf(tmp_5, 65536.0F);
  }

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion1'
   */
  rty_body_vel->body_vel_z = (int16_T)(tmp_5 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_5 : (int32_T)(int16_T)(uint16_T)tmp_5);

  /* DataTypeConversion: '<S3>/Data Type Conversion3' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   */
  tmp_5 = floorf(localDW->UnitDelay_DSTATE_g);
  if (rtIsNaNF(tmp_5) || rtIsInfF(tmp_5)) {
    tmp_5 = 0.0F;
  } else {
    tmp_5 = fmodf(tmp_5, 65536.0F);
  }

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion3'
   */
  rty_body_vel->body_vel_yaw = (int16_T)(tmp_5 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_5 : (int32_T)(int16_T)(uint16_T)tmp_5);

  /* BusCreator: '<S4>/Bus Creator' incorporates:
   *  MATLAB Function: '<S4>/MATLAB Function3'
   *  Switch: '<S4>/Switch'
   */
  rty_stable->center_stable = (localDW->center_stable_cnt >= localC->Switch[0]);
  rty_stable->alt_stable = (localDW->alt_stable_cnt >= localC->Switch[1]);
  rty_stable->yaw_stable = (localDW->yaw_stable_cnt >= localC->Switch[2]);

  /* Update for UnitDelay: '<S9>/Unit Delay' */
  localDW->UnitDelay_DSTATE = rtb_Saturation;

  /* Update for Delay: '<S31>/Delay2' */
  localDW->Delay2_DSTATE = error_idx_1;

  /* Update for Memory: '<S28>/Memory' */
  localDW->Memory_PreviousInput = scale;

  /* Update for Delay: '<S17>/Delay2' */
  localDW->Delay2_DSTATE_a = absxk;

  /* Update for Memory: '<S14>/Memory' */
  localDW->Memory_PreviousInput_n = error_idx_0;

  /* Update for Delay: '<S24>/Delay2' */
  localDW->Delay2_DSTATE_i = rtb_z_ki_error_with_e;

  /* Update for Memory: '<S21>/Memory' */
  localDW->Memory_PreviousInput_m = rtu_radar_data->radar_posz;

  /* Update for Delay: '<S38>/Delay2' */
  localDW->Delay2_DSTATE_c = rtb_Saturation_e;

  /* Update for Memory: '<S35>/Memory' incorporates:
   *  Gain: '<S3>/Gain'
   */
  localDW->Memory_PreviousInput_nu = -t;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
