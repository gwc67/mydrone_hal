/*
 * File: pos_pid.c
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

  /* SignalConversion generated from: '<S40>/ SFunction ' incorporates:
   *  DataTypeConversion: '<S4>/Data Type Conversion2'
   *  MATLAB Function: '<S5>/MATLAB Function'
   */
  rtb_DataTypeConversion2[0] = rtu_target->target_x;
  rtb_DataTypeConversion2[1] = rtu_target->target_y;

  /* MATLAB Function: '<S5>/MATLAB Function' incorporates:
   *  DataTypeConversion: '<S4>/Data Type Conversion2'
   *  SignalConversion generated from: '<S40>/ SFunction '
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

  /* Abs: '<S28>/Abs' incorporates:
   *  Abs: '<S26>/Abs'
   *  Abs: '<S27>/Abs'
   *  Constant: '<S4>/Constant8'
   *  Sum: '<S10>/Sum1'
   */
  absxk = fabsf(0.0F - scale);

  /* Lookup_n-D: '<S28>/1-D Lookup Table' incorporates:
   *  Abs: '<S28>/Abs'
   *  Constant: '<S28>/Constant1'
   *  Constant: '<S28>/Constant2'
   */
  rtb_Saturation_e = look1_iflf_linlcapw(absxk, &pos_err_table[0],
    &kp_gain_table[0], 3U);

  /* Sum: '<S30>/Sum' incorporates:
   *  Constant: '<S10>/Constant2'
   *  Constant: '<S27>/Constant1'
   *  Constant: '<S27>/Constant2'
   *  Constant: '<S27>/Constant3'
   *  Constant: '<S4>/Constant8'
   *  Lookup_n-D: '<S27>/1-D Lookup Table'
   *  Product: '<S27>/Product'
   *  Product: '<S30>/Product'
   *  Sum: '<S10>/Sum'
   *  Sum: '<S10>/Sum1'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S10>/Unit Delay1'
   */
  error_idx_1 = (0.0F - scale) * (look1_iflf_linlcapw(absxk, &pos_err_table[0],
    &ki_gain_table[0], 3U) * pos_pid_ki) * 0.01F + (localDW->UnitDelay_DSTATE -
    localDW->UnitDelay1_DSTATE);

  /* Delay: '<S32>/Delay2' incorporates:
   *  Delay: '<S18>/Delay'
   *  Delay: '<S18>/Delay2'
   *  Delay: '<S25>/Delay'
   *  Delay: '<S25>/Delay2'
   *  Delay: '<S32>/Delay'
   *  Delay: '<S39>/Delay'
   *  Delay: '<S39>/Delay2'
   */
  k = (rtu_reset_signal > 0);
  if ((((localZCE->Delay2_Reset_ZCE == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE != UNINITIALIZED_ZCSIG)) || (rtu_reset_signal
       != 0)) {
    localDW->Delay2_DSTATE = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE = (ZCSigState)(rtu_reset_signal > 0);

  /* Delay: '<S32>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE != UNINITIALIZED_ZCSIG)) || (rtu_reset_signal
       != 0)) {
    localDW->Delay_DSTATE = 0.0F;
  }

  localZCE->Delay_Reset_ZCE = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S32>/Sum1' incorporates:
   *  Delay: '<S32>/Delay'
   *  Delay: '<S32>/Delay2'
   *  Gain: '<S32>/Gain'
   *  Sum: '<S32>/Sum'
   */
  localDW->Delay_DSTATE += (error_idx_1 + localDW->Delay2_DSTATE) * 0.005F;

  /* Saturate: '<S30>/Saturation' incorporates:
   *  Delay: '<S32>/Delay'
   */
  if (localDW->Delay_DSTATE > vel_intrgral_max) {
    localDW->UnitDelay_DSTATE = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE < vel_intrgral_min) {
    localDW->UnitDelay_DSTATE = vel_intrgral_min;
  } else {
    localDW->UnitDelay_DSTATE = localDW->Delay_DSTATE;
  }

  /* End of Saturate: '<S30>/Saturation' */

  /* Lookup_n-D: '<S26>/1-D Lookup Table' incorporates:
   *  Constant: '<S26>/Constant1'
   *  Constant: '<S26>/Constant2'
   */
  absxk = look1_iflf_linlcapw(absxk, &pos_err_table[0], &kd_gain_table[0], 3U);

  /* Product: '<S31>/Product' incorporates:
   *  Constant: '<S28>/Constant'
   *  Constant: '<S4>/Constant8'
   *  Product: '<S28>/Product'
   *  Sum: '<S10>/Sum1'
   */
  rtb_Saturation_a = rtb_Saturation_e * pos_pid_kp * (0.0F - scale);

  /* Saturate: '<S31>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Sum: '<S10>/Add' incorporates:
   *  Constant: '<S10>/Constant2'
   *  Constant: '<S26>/Constant4'
   *  Gain: '<S29>/Gain'
   *  Memory: '<S29>/Memory'
   *  Product: '<S26>/Product'
   *  Product: '<S29>/Divide'
   *  Saturate: '<S31>/Saturation'
   *  Sum: '<S29>/Subtract'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S10>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE = (scale - localDW->Memory_PreviousInput) * -(absxk
    * 0.0F) / 0.01F + (rtb_Saturation_a + localDW->UnitDelay_DSTATE);

  /* Saturate: '<S10>/Saturation' incorporates:
   *  UnitDelay: '<S10>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE > vel_out_max) {
    rtb_Saturation = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE < vel_out_min) {
    rtb_Saturation = vel_out_min;
  } else {
    rtb_Saturation = localDW->UnitDelay1_DSTATE;
  }

  /* End of Saturate: '<S10>/Saturation' */

  /* Sum: '<S8>/Sum1' incorporates:
   *  MATLAB Function: '<S5>/MATLAB Function'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->modulus - error_idx_0;

  /* Abs: '<S14>/Abs' incorporates:
   *  Abs: '<S13>/Abs'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Saturation_hm_tmp = fabsf(localDW->UnitDelay_DSTATE);

  /* Product: '<S17>/Product' incorporates:
   *  Abs: '<S14>/Abs'
   *  Constant: '<S14>/Constant'
   *  Constant: '<S14>/Constant1'
   *  Constant: '<S14>/Constant2'
   *  Lookup_n-D: '<S14>/1-D Lookup Table'
   *  Product: '<S14>/Product'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Saturation_a = look1_iflf_linlcapw(rtb_Saturation_hm_tmp, &pos_err_table[0],
    &kp_gain_table[0], 3U) * pos_pid_kp * localDW->UnitDelay_DSTATE;

  /* Sum: '<S16>/Sum' incorporates:
   *  Constant: '<S13>/Constant1'
   *  Constant: '<S13>/Constant2'
   *  Constant: '<S13>/Constant3'
   *  Constant: '<S8>/Constant2'
   *  Lookup_n-D: '<S13>/1-D Lookup Table'
   *  Product: '<S13>/Product'
   *  Product: '<S16>/Product'
   *  Sum: '<S8>/Sum'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  absxk = look1_iflf_linlcapw(rtb_Saturation_hm_tmp, &pos_err_table[0],
    &ki_gain_table[0], 3U) * pos_pid_ki * localDW->UnitDelay_DSTATE * 0.01F +
    (localDW->UnitDelay_DSTATE_m - localDW->UnitDelay1_DSTATE_g);

  /* Delay: '<S18>/Delay2' */
  if ((((localZCE->Delay2_Reset_ZCE_k == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE_k != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay2_DSTATE_a = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE_k = localZCE->Delay2_Reset_ZCE;

  /* Delay: '<S18>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE_m == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE_m != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay_DSTATE_j = 0.0F;
  }

  localZCE->Delay_Reset_ZCE_m = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S18>/Sum1' incorporates:
   *  Delay: '<S18>/Delay'
   *  Delay: '<S18>/Delay2'
   *  Gain: '<S18>/Gain'
   *  Sum: '<S18>/Sum'
   */
  localDW->Delay_DSTATE_j += (absxk + localDW->Delay2_DSTATE_a) * 0.005F;

  /* Abs: '<S12>/Abs' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = rtb_Saturation_hm_tmp;

  /* Lookup_n-D: '<S12>/1-D Lookup Table' incorporates:
   *  Constant: '<S12>/Constant1'
   *  Constant: '<S12>/Constant2'
   *  Lookup_n-D: '<S33>/1-D Lookup Table'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = look1_iflf_linlcapw(localDW->UnitDelay_DSTATE,
    &pos_err_table[0], &kd_gain_table[0], 3U);

  /* Saturate: '<S17>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Saturate: '<S16>/Saturation' incorporates:
   *  Delay: '<S18>/Delay'
   */
  if (localDW->Delay_DSTATE_j > vel_intrgral_max) {
    tmp_5 = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE_j < vel_intrgral_min) {
    tmp_5 = vel_intrgral_min;
  } else {
    tmp_5 = localDW->Delay_DSTATE_j;
  }

  /* Sum: '<S8>/Add' incorporates:
   *  Constant: '<S12>/Constant4'
   *  Constant: '<S8>/Constant2'
   *  Gain: '<S15>/Gain'
   *  Memory: '<S15>/Memory'
   *  Product: '<S12>/Product'
   *  Product: '<S15>/Divide'
   *  Saturate: '<S16>/Saturation'
   *  Saturate: '<S17>/Saturation'
   *  Sum: '<S15>/Subtract'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE_g = (error_idx_0 - localDW->Memory_PreviousInput_n)
    * -(localDW->UnitDelay_DSTATE * 0.0F) / 0.01F + (rtb_Saturation_a + tmp_5);

  /* Saturate: '<S8>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE_g > vel_out_max) {
    localDW->UnitDelay_DSTATE_m = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_g < vel_out_min) {
    localDW->UnitDelay_DSTATE_m = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE_m = localDW->UnitDelay1_DSTATE_g;
  }

  /* End of Saturate: '<S8>/Saturation' */

  /* SignalConversion: '<S4>/Signal Conversion' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  vel[0] = rtb_Saturation;
  vel[1] = localDW->UnitDelay_DSTATE_m;

  /* MATLAB Function: '<S5>/MATLAB Function4' incorporates:
   *  SignalConversion generated from: '<S42>/ SFunction '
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

  /* End of MATLAB Function: '<S5>/MATLAB Function4' */

  /* MATLAB Function: '<S5>/MATLAB Function3' incorporates:
   *  SignalConversion generated from: '<S41>/ SFunction '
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

  /* MATLAB Function: '<S4>/MATLAB Function1' incorporates:
   *  Sum: '<S5>/Add'
   */
  rtb_Saturation_e = sinf(1.57079637F - theta_1);
  rtb_z_ki_error_with_e = cosf(1.57079637F - theta_1);
  world_vel[0] = rtb_z_ki_error_with_e * vel[0] + rtb_Saturation_e * vel[1];
  world_vel[1] = -rtb_Saturation_e * vel[0] + rtb_z_ki_error_with_e * vel[1];

  /* DataTypeConversion: '<S4>/Data Type Conversion2' incorporates:
   *  MATLAB Function: '<S4>/MATLAB Function2'
   *  SignalConversion generated from: '<S7>/ SFunction '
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

  /* Sum: '<S9>/Sum1' */
  rtb_body_vel_yaw = (int16_T)(rtu_target->target_z - rtu_radar_data->radar_posz);

  /* Abs: '<S21>/Abs' */
  if (rtb_body_vel_yaw < 0) {
    /* Abs: '<S20>/Abs' incorporates:
     *  Abs: '<S19>/Abs'
     */
    y_idx_1 = (int16_T)-rtb_body_vel_yaw;
  } else {
    /* Abs: '<S20>/Abs' incorporates:
     *  Abs: '<S19>/Abs'
     */
    y_idx_1 = rtb_body_vel_yaw;
  }

  /* Product: '<S21>/Product' incorporates:
   *  Abs: '<S21>/Abs'
   *  Constant: '<S21>/Constant'
   *  Constant: '<S21>/Constant1'
   *  Constant: '<S21>/Constant2'
   *  Lookup_n-D: '<S21>/1-D Lookup Table'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = (real32_T)look1_is16bflftfIs16_linlcapw(y_idx_1,
    &pos_err_table[0], &kp_gain_table[0], 3U) * pos_pid_z_kp;

  /* Product: '<S24>/Product' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Saturation_a = localDW->UnitDelay_DSTATE * (real32_T)rtb_body_vel_yaw;

  /* Product: '<S20>/Product' incorporates:
   *  Constant: '<S20>/Constant1'
   *  Constant: '<S20>/Constant2'
   *  Constant: '<S20>/Constant3'
   *  Lookup_n-D: '<S20>/1-D Lookup Table'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = (real32_T)look1_is16bflftfIs16_linlcapw(y_idx_1,
    &pos_err_table[0], &ki_gain_table[0], 3U) * pos_pid_z_ki;

  /* Product: '<S23>/Product' incorporates:
   *  Constant: '<S9>/Constant2'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Saturation_e = (real32_T)rtb_body_vel_yaw * localDW->UnitDelay_DSTATE *
    0.01F;

  /* UnitDelay: '<S9>/Unit Delay1' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->UnitDelay1_DSTATE_d;

  /* Sum: '<S23>/Sum' incorporates:
   *  Sum: '<S9>/Sum2'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_z_ki_error_with_e = (localDW->UnitDelay_DSTATE_d -
    localDW->UnitDelay_DSTATE) + rtb_Saturation_e;

  /* Delay: '<S25>/Delay2' */
  if ((((localZCE->Delay2_Reset_ZCE_a == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE_a != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay2_DSTATE_i = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE_a = localZCE->Delay2_Reset_ZCE;

  /* Delay: '<S25>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE_j == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE_j != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay_DSTATE_b = 0.0F;
  }

  localZCE->Delay_Reset_ZCE_j = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S25>/Sum1' incorporates:
   *  Delay: '<S25>/Delay'
   *  Delay: '<S25>/Delay2'
   *  Gain: '<S25>/Gain'
   *  Sum: '<S25>/Sum'
   */
  localDW->Delay_DSTATE_b += (rtb_z_ki_error_with_e + localDW->Delay2_DSTATE_i) *
    0.005F;

  /* Saturate: '<S23>/Saturation' incorporates:
   *  Delay: '<S25>/Delay'
   */
  if (localDW->Delay_DSTATE_b > vel_intrgral_max) {
    localDW->UnitDelay_DSTATE = vel_intrgral_max;
  } else if (localDW->Delay_DSTATE_b < vel_intrgral_min) {
    localDW->UnitDelay_DSTATE = vel_intrgral_min;
  } else {
    localDW->UnitDelay_DSTATE = localDW->Delay_DSTATE_b;
  }

  /* End of Saturate: '<S23>/Saturation' */

  /* Saturate: '<S24>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Sum: '<S9>/Add' incorporates:
   *  Saturate: '<S24>/Saturation'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE_d = rtb_Saturation_a + localDW->UnitDelay_DSTATE;

  /* Saturate: '<S9>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE_d > vel_out_max) {
    localDW->UnitDelay_DSTATE_d = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_d < vel_out_min) {
    localDW->UnitDelay_DSTATE_d = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE_d = localDW->UnitDelay1_DSTATE_d;
  }

  /* End of Saturate: '<S9>/Saturation' */

  /* Sum: '<S11>/Sum1' incorporates:
   *  Constant: '<S4>/Constant12'
   *  Gain: '<S4>/Gain'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = 0.0F - (-t);

  /* Abs: '<S35>/Abs' incorporates:
   *  Abs: '<S34>/Abs'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Saturation_hm_tmp = fabsf(localDW->UnitDelay_DSTATE);

  /* Lookup_n-D: '<S35>/1-D Lookup Table' incorporates:
   *  Abs: '<S35>/Abs'
   *  Constant: '<S35>/Constant1'
   *  Constant: '<S35>/Constant2'
   */
  rtb_Saturation_a = look1_iflf_linlcapw(rtb_Saturation_hm_tmp,
    drone_algorithm_ConstP.pooled2, &kp_gain_table[0], 3U);

  /* Product: '<S38>/Product' incorporates:
   *  Constant: '<S35>/Constant'
   *  Product: '<S35>/Product'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Saturation_a = rtb_Saturation_a * pos_yaw_kp * localDW->UnitDelay_DSTATE;

  /* Lookup_n-D: '<S34>/1-D Lookup Table' incorporates:
   *  Constant: '<S34>/Constant1'
   *  Constant: '<S34>/Constant2'
   */
  rtb_Saturation_e = look1_iflf_linlcapw(rtb_Saturation_hm_tmp,
    drone_algorithm_ConstP.pooled2, &ki_gain_table[0], 3U);

  /* Sum: '<S37>/Sum' incorporates:
   *  Constant: '<S11>/Constant2'
   *  Constant: '<S34>/Constant3'
   *  Product: '<S34>/Product'
   *  Product: '<S37>/Product'
   *  Sum: '<S11>/Sum'
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S11>/Unit Delay'
   *  UnitDelay: '<S11>/Unit Delay1'
   */
  rtb_Saturation_e = rtb_Saturation_e * pos_yaw_ki * localDW->UnitDelay_DSTATE *
    0.01F + (localDW->UnitDelay_DSTATE_g - localDW->UnitDelay1_DSTATE_g3);

  /* Delay: '<S39>/Delay2' */
  if ((((localZCE->Delay2_Reset_ZCE_i == POS_ZCSIG) != k) &&
       (localZCE->Delay2_Reset_ZCE_i != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay2_DSTATE_c = 0.0F;
  }

  localZCE->Delay2_Reset_ZCE_i = localZCE->Delay2_Reset_ZCE;

  /* Delay: '<S39>/Delay' */
  if ((((localZCE->Delay_Reset_ZCE_f == POS_ZCSIG) != k) &&
       (localZCE->Delay_Reset_ZCE_f != UNINITIALIZED_ZCSIG)) ||
      (rtu_reset_signal != 0)) {
    localDW->Delay_DSTATE_bf = 0.0F;
  }

  localZCE->Delay_Reset_ZCE_f = localZCE->Delay2_Reset_ZCE;

  /* Sum: '<S39>/Sum1' incorporates:
   *  Delay: '<S39>/Delay'
   *  Delay: '<S39>/Delay2'
   *  Gain: '<S39>/Gain'
   *  Sum: '<S39>/Sum'
   */
  localDW->Delay_DSTATE_bf += (rtb_Saturation_e + localDW->Delay2_DSTATE_c) *
    0.005F;

  /* Abs: '<S33>/Abs' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = rtb_Saturation_hm_tmp;

  /* Lookup_n-D: '<S33>/1-D Lookup Table' incorporates:
   *  Constant: '<S33>/Constant1'
   *  Constant: '<S33>/Constant2'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = look1_iflf_linlcapw(localDW->UnitDelay_DSTATE,
    drone_algorithm_ConstP.pooled2, &kd_gain_table[0], 3U);

  /* Saturate: '<S38>/Saturation' */
  if (rtb_Saturation_a > vel_out_max) {
    rtb_Saturation_a = vel_out_max;
  } else if (rtb_Saturation_a < vel_out_min) {
    rtb_Saturation_a = vel_out_min;
  }

  /* Saturate: '<S37>/Saturation' incorporates:
   *  Delay: '<S39>/Delay'
   */
  if (localDW->Delay_DSTATE_bf > 4.0F) {
    rtb_Saturation_hm_tmp = 4.0F;
  } else if (localDW->Delay_DSTATE_bf < -4.0F) {
    rtb_Saturation_hm_tmp = -4.0F;
  } else {
    rtb_Saturation_hm_tmp = localDW->Delay_DSTATE_bf;
  }

  /* Sum: '<S11>/Add' incorporates:
   *  Constant: '<S11>/Constant2'
   *  Constant: '<S33>/Constant4'
   *  Gain: '<S36>/Gain'
   *  Gain: '<S4>/Gain'
   *  Memory: '<S36>/Memory'
   *  Product: '<S33>/Product'
   *  Product: '<S36>/Divide'
   *  Saturate: '<S37>/Saturation'
   *  Saturate: '<S38>/Saturation'
   *  Sum: '<S36>/Subtract'
   *  UnitDelay: '<S10>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_g3 = (-t - localDW->Memory_PreviousInput_nu) *
    -(localDW->UnitDelay_DSTATE * 0.0F) / 0.01F + (rtb_Saturation_a +
    rtb_Saturation_hm_tmp);

  /* Saturate: '<S11>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_g3 > vel_out_max) {
    localDW->UnitDelay_DSTATE_g = vel_out_max;
  } else if (localDW->UnitDelay1_DSTATE_g3 < vel_out_min) {
    localDW->UnitDelay_DSTATE_g = vel_out_min;
  } else {
    localDW->UnitDelay_DSTATE_g = localDW->UnitDelay1_DSTATE_g3;
  }

  /* End of Saturate: '<S11>/Saturation' */

  /* BusCreator: '<S4>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S4>/Data Type Conversion2'
   */
  rty_body_vel->body_vel_x = (int16_T)(tmp_5 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_5 : (int32_T)(int16_T)(uint16_T)tmp_5);
  rty_body_vel->body_vel_y = (int16_T)(tmp < 0.0F ? (int32_T)(int16_T)-(int16_T)
    (uint16_T)-tmp : (int32_T)(int16_T)(uint16_T)tmp);

  /* DataTypeConversion: '<S4>/Data Type Conversion1' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  tmp_5 = floorf(localDW->UnitDelay_DSTATE_d);
  if (rtIsNaNF(tmp_5) || rtIsInfF(tmp_5)) {
    tmp_5 = 0.0F;
  } else {
    tmp_5 = fmodf(tmp_5, 65536.0F);
  }

  /* BusCreator: '<S4>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S4>/Data Type Conversion1'
   */
  rty_body_vel->body_vel_z = (int16_T)(tmp_5 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_5 : (int32_T)(int16_T)(uint16_T)tmp_5);

  /* DataTypeConversion: '<S4>/Data Type Conversion3' incorporates:
   *  UnitDelay: '<S11>/Unit Delay'
   */
  tmp_5 = floorf(localDW->UnitDelay_DSTATE_g);
  if (rtIsNaNF(tmp_5) || rtIsInfF(tmp_5)) {
    tmp_5 = 0.0F;
  } else {
    tmp_5 = fmodf(tmp_5, 65536.0F);
  }

  /* BusCreator: '<S4>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S4>/Data Type Conversion3'
   */
  rty_body_vel->body_vel_yaw = (int16_T)(tmp_5 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_5 : (int32_T)(int16_T)(uint16_T)tmp_5);

  /* BusCreator: '<S5>/Bus Creator' incorporates:
   *  MATLAB Function: '<S5>/MATLAB Function3'
   *  Switch: '<S5>/Switch'
   */
  rty_stable->center_stable = (localDW->center_stable_cnt >= localC->Switch[0]);
  rty_stable->alt_stable = (localDW->alt_stable_cnt >= localC->Switch[1]);
  rty_stable->yaw_stable = (localDW->yaw_stable_cnt >= localC->Switch[2]);

  /* Update for UnitDelay: '<S10>/Unit Delay' */
  localDW->UnitDelay_DSTATE = rtb_Saturation;

  /* Update for Delay: '<S32>/Delay2' */
  localDW->Delay2_DSTATE = error_idx_1;

  /* Update for Memory: '<S29>/Memory' */
  localDW->Memory_PreviousInput = scale;

  /* Update for Delay: '<S18>/Delay2' */
  localDW->Delay2_DSTATE_a = absxk;

  /* Update for Memory: '<S15>/Memory' */
  localDW->Memory_PreviousInput_n = error_idx_0;

  /* Update for Delay: '<S25>/Delay2' */
  localDW->Delay2_DSTATE_i = rtb_z_ki_error_with_e;

  /* Update for Memory: '<S22>/Memory' */
  localDW->Memory_PreviousInput_m = rtu_radar_data->radar_posz;

  /* Update for Delay: '<S39>/Delay2' */
  localDW->Delay2_DSTATE_c = rtb_Saturation_e;

  /* Update for Memory: '<S36>/Memory' incorporates:
   *  Gain: '<S4>/Gain'
   */
  localDW->Memory_PreviousInput_nu = -t;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
