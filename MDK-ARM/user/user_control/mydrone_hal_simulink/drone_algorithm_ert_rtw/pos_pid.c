/*
 * File: pos_pid.c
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

#include "drone_algorithm_types.h"
#include "pos_pid.h"
#include <math.h>
#include "drone_algorithm_private.h"
#include "rt_nonfinite.h"
#include "rtwtypes.h"
#include "drone_algorithm.h"
#include "rt_defines.h"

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
             *rtu_target, stable_T *rty_stable, body_vel_T *rty_body_vel, const
             ConstB_pos_pid_T *localC, DW_pos_pid_T *localDW)
{
  int32_T k;
  int32_T tmp_0;
  int32_T tmp_1;
  int32_T tmp_2;
  real32_T absxk;
  real32_T error_idx_0;
  real32_T error_idx_1;
  real32_T rtb_Product_i;
  real32_T rtb_Product_j;
  real32_T rtb_Sum_i;
  real32_T rtb_Sum_p;
  real32_T scale;
  real32_T t;
  real32_T tmp_3;
  uint32_T tmp;
  int16_T rtb_DataTypeConversion2[2];
  int16_T rtb_body_vel_z;
  int16_T y_idx_1;
  int16_T y_idx_2;
  boolean_T b_p;
  boolean_T exitg1;
  boolean_T p;

  /* SignalConversion generated from: '<S23>/ SFunction ' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   *  MATLAB Function: '<S4>/MATLAB Function'
   */
  rtb_DataTypeConversion2[0] = rtu_target->target_x;
  rtb_DataTypeConversion2[1] = rtu_target->target_y;

  /* MATLAB Function: '<S4>/MATLAB Function' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   *  SignalConversion generated from: '<S23>/ SFunction '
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
      rtb_Sum_p = 1.0F;
      scale = absxk;
    } else {
      t = absxk / 1.29246971E-26F;
      rtb_Sum_p = t * t;
    }

    localDW->start_point[1] = localDW->last_target_point[1];
    error_idx_1 = (real32_T)rtu_target->target_y - localDW->last_target_point[1];
    absxk = fabsf(error_idx_1);
    if (absxk > scale) {
      t = scale / absxk;
      rtb_Sum_p = rtb_Sum_p * t * t + 1.0F;
      scale = absxk;
    } else {
      t = absxk / scale;
      rtb_Sum_p += t * t;
    }

    rtb_Sum_p = scale * sqrtf(rtb_Sum_p);
    if (rtb_Sum_p > 2.22044605E-16F) {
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

  /* Sum: '<S8>/Sum' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  error_idx_1 = localDW->UnitDelay_DSTATE - localDW->UnitDelay1_DSTATE;

  /* UnitDelay: '<S15>/Unit Delay' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->UnitDelay_DSTATE_g;

  /* Sum: '<S15>/Add' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Constant: '<S3>/Constant3'
   *  Constant: '<S3>/Constant8'
   *  Product: '<S15>/Product'
   *  Sum: '<S8>/Sum1'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE += (0.0F - scale) * pos_pid_ki * 0.01F + error_idx_1;

  /* Saturate: '<S15>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE > vel_intrgral_max) {
    /* Saturate: '<S15>/Saturation' */
    localDW->UnitDelay_DSTATE_g = vel_intrgral_max;
  } else if (localDW->UnitDelay_DSTATE < -vel_intrgral_max) {
    /* Saturate: '<S15>/Saturation' */
    localDW->UnitDelay_DSTATE_g = -vel_intrgral_max;
  } else {
    /* Saturate: '<S15>/Saturation' */
    localDW->UnitDelay_DSTATE_g = localDW->UnitDelay_DSTATE;
  }

  /* End of Saturate: '<S15>/Saturation' */

  /* Memory: '<S14>/Memory' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->Memory_PreviousInput;

  /* Product: '<S14>/Divide' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Sum: '<S14>/Subtract'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = (scale - localDW->UnitDelay_DSTATE) *
    localC->Gain_d / 0.01F;

  /* Saturate: '<S14>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE > 10.0F) {
    localDW->UnitDelay_DSTATE = 10.0F;
  } else if (localDW->UnitDelay_DSTATE < -10.0F) {
    localDW->UnitDelay_DSTATE = -10.0F;
  }

  /* End of Saturate: '<S14>/Saturation' */

  /* Sum: '<S8>/Add' incorporates:
   *  Constant: '<S3>/Constant6'
   *  Constant: '<S3>/Constant8'
   *  Product: '<S16>/Product'
   *  Sum: '<S8>/Sum1'
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE = ((0.0F - scale) * pos_pid_kp +
    localDW->UnitDelay_DSTATE_g) + localDW->UnitDelay_DSTATE;

  /* Saturate: '<S8>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE > 15.0F) {
    error_idx_1 = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE < -15.0F) {
    error_idx_1 = -15.0F;
  } else {
    error_idx_1 = localDW->UnitDelay1_DSTATE;
  }

  /* End of Saturate: '<S8>/Saturation' */

  /* Sum: '<S7>/Sum1' incorporates:
   *  MATLAB Function: '<S4>/MATLAB Function'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->modulus - error_idx_0;

  /* Product: '<S13>/Product' incorporates:
   *  Constant: '<S3>/Constant6'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  absxk = pos_pid_kp * localDW->UnitDelay_DSTATE;

  /* Product: '<S12>/Product' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Constant: '<S3>/Constant3'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  t = localDW->UnitDelay_DSTATE * pos_pid_ki * 0.01F;

  /* UnitDelay: '<S7>/Unit Delay1' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->UnitDelay1_DSTATE_n;

  /* Sum: '<S7>/Sum' incorporates:
   *  UnitDelay: '<S7>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  rtb_Sum_p = localDW->UnitDelay_DSTATE_gs - localDW->UnitDelay_DSTATE;

  /* UnitDelay: '<S12>/Unit Delay' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->UnitDelay_DSTATE_e;

  /* Sum: '<S12>/Add' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE += t + rtb_Sum_p;

  /* Saturate: '<S12>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE > vel_intrgral_max) {
    /* Saturate: '<S12>/Saturation' */
    localDW->UnitDelay_DSTATE_e = vel_intrgral_max;
  } else if (localDW->UnitDelay_DSTATE < -vel_intrgral_max) {
    /* Saturate: '<S12>/Saturation' */
    localDW->UnitDelay_DSTATE_e = -vel_intrgral_max;
  } else {
    /* Saturate: '<S12>/Saturation' */
    localDW->UnitDelay_DSTATE_e = localDW->UnitDelay_DSTATE;
  }

  /* End of Saturate: '<S12>/Saturation' */

  /* Memory: '<S11>/Memory' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = localDW->Memory_PreviousInput_b;

  /* Product: '<S11>/Divide' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Sum: '<S11>/Subtract'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = (error_idx_0 - localDW->UnitDelay_DSTATE) *
    localC->Gain / 0.01F;

  /* Saturate: '<S11>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE > 10.0F) {
    localDW->UnitDelay_DSTATE = 10.0F;
  } else if (localDW->UnitDelay_DSTATE < -10.0F) {
    localDW->UnitDelay_DSTATE = -10.0F;
  }

  /* End of Saturate: '<S11>/Saturation' */

  /* Sum: '<S7>/Add' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_n = (absxk + localDW->UnitDelay_DSTATE_e) +
    localDW->UnitDelay_DSTATE;

  /* Saturate: '<S7>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_n > 15.0F) {
    localDW->UnitDelay_DSTATE_gs = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE_n < -15.0F) {
    localDW->UnitDelay_DSTATE_gs = -15.0F;
  } else {
    localDW->UnitDelay_DSTATE_gs = localDW->UnitDelay1_DSTATE_n;
  }

  /* End of Saturate: '<S7>/Saturation' */

  /* SignalConversion: '<S3>/Signal Conversion' incorporates:
   *  UnitDelay: '<S7>/Unit Delay'
   */
  vel[0] = error_idx_1;
  vel[1] = localDW->UnitDelay_DSTATE_gs;

  /* MATLAB Function: '<S3>/MATLAB Function1' */
  absxk = sinf(1.57079637F - theta_1);
  t = cosf(1.57079637F - theta_1);
  world_vel[0] = t * vel[0] + absxk * vel[1];
  world_vel[1] = -absxk * vel[0] + t * vel[1];

  /* DataTypeConversion: '<S3>/Data Type Conversion2' incorporates:
   *  MATLAB Function: '<S3>/MATLAB Function2'
   *  SignalConversion generated from: '<S6>/ SFunction '
   */
  rtb_Sum_p = floorf(((1.0F - rtu_radar_data->qy * rtu_radar_data->qy * 2.0F) -
                      rtu_radar_data->qz * rtu_radar_data->qz * 2.0F) *
                     world_vel[0] + (2.0F * rtu_radar_data->qx *
    rtu_radar_data->qy + 2.0F * rtu_radar_data->qw * rtu_radar_data->qz) *
                     world_vel[1]);
  if (rtIsNaNF(rtb_Sum_p) || rtIsInfF(rtb_Sum_p)) {
    rtb_Sum_p = 0.0F;
  } else {
    rtb_Sum_p = fmodf(rtb_Sum_p, 65536.0F);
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

  /* Sum: '<S9>/Sum1' */
  rtb_body_vel_z = (int16_T)(rtu_target->target_z - rtu_radar_data->radar_posz);

  /* Product: '<S19>/Product' incorporates:
   *  Constant: '<S3>/Constant7'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE = pos_pid_z_kp * (real32_T)rtb_body_vel_z;

  /* Sum: '<S9>/Sum' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  absxk = localDW->UnitDelay_DSTATE_m - localDW->UnitDelay1_DSTATE_a;

  /* UnitDelay: '<S18>/Unit Delay' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = localDW->UnitDelay_DSTATE_c;

  /* Saturate: '<S18>/Saturation' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Constant: '<S3>/Constant4'
   *  Product: '<S18>/Product'
   *  Sum: '<S18>/Add'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_c = ((real32_T)rtb_body_vel_z * pos_pid_z_ki * 0.01F
    + absxk) + localDW->UnitDelay_DSTATE_m;

  /* Saturate: '<S18>/Saturation' */
  if (localDW->UnitDelay_DSTATE_c > vel_intrgral_max) {
    /* Saturate: '<S18>/Saturation' */
    localDW->UnitDelay_DSTATE_c = vel_intrgral_max;
  } else if (localDW->UnitDelay_DSTATE_c < -vel_intrgral_max) {
    /* Saturate: '<S18>/Saturation' */
    localDW->UnitDelay_DSTATE_c = -vel_intrgral_max;
  }

  /* End of Saturate: '<S18>/Saturation' */

  /* Product: '<S17>/Divide' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Memory: '<S17>/Memory'
   *  Sum: '<S17>/Subtract'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = (real32_T)(int16_T)(rtu_radar_data->radar_posz -
    localDW->Memory_PreviousInput_i) * localC->Gain_c / 0.01F;

  /* Saturate: '<S17>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE_m > 10.0F) {
    localDW->UnitDelay_DSTATE_m = 10.0F;
  } else if (localDW->UnitDelay_DSTATE_m < -10.0F) {
    localDW->UnitDelay_DSTATE_m = -10.0F;
  }

  /* End of Saturate: '<S17>/Saturation' */

  /* Sum: '<S9>/Add' incorporates:
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE_a = (localDW->UnitDelay_DSTATE +
    localDW->UnitDelay_DSTATE_c) + localDW->UnitDelay_DSTATE_m;

  /* Saturate: '<S9>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE_a > 15.0F) {
    absxk = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE_a < -15.0F) {
    absxk = -15.0F;
  } else {
    absxk = localDW->UnitDelay1_DSTATE_a;
  }

  /* End of Saturate: '<S9>/Saturation' */

  /* MATLAB Function: '<S4>/MATLAB Function4' incorporates:
   *  SignalConversion generated from: '<S25>/ SFunction '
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

  /* Sum: '<S10>/Sum1' incorporates:
   *  Constant: '<S3>/Constant12'
   *  Gain: '<S3>/Gain'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = 0.0F - (-t);

  /* Product: '<S22>/Product' incorporates:
   *  Constant: '<S3>/Constant1'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Product_j = pos_yaw_kp * localDW->UnitDelay_DSTATE_m;

  /* Product: '<S21>/Product' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Constant: '<S3>/Constant5'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Product_i = localDW->UnitDelay_DSTATE_m * pos_yaw_ki * 0.01F;

  /* UnitDelay: '<S10>/Unit Delay1' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = localDW->UnitDelay1_DSTATE_l;

  /* Sum: '<S10>/Sum' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  rtb_Sum_i = localDW->UnitDelay_DSTATE_l - localDW->UnitDelay_DSTATE_m;

  /* UnitDelay: '<S21>/Unit Delay' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = localDW->UnitDelay_DSTATE_p;

  /* Sum: '<S21>/Add' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m += rtb_Product_i + rtb_Sum_i;

  /* Saturate: '<S21>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE_m > 5.0F) {
    /* Saturate: '<S21>/Saturation' */
    localDW->UnitDelay_DSTATE_p = 5.0F;
  } else if (localDW->UnitDelay_DSTATE_m < -5.0F) {
    /* Saturate: '<S21>/Saturation' */
    localDW->UnitDelay_DSTATE_p = -5.0F;
  } else {
    /* Saturate: '<S21>/Saturation' */
    localDW->UnitDelay_DSTATE_p = localDW->UnitDelay_DSTATE_m;
  }

  /* End of Saturate: '<S21>/Saturation' */

  /* Memory: '<S20>/Memory' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = localDW->Memory_PreviousInput_d;

  /* Product: '<S20>/Divide' incorporates:
   *  Constant: '<S3>/Constant2'
   *  Gain: '<S3>/Gain'
   *  Sum: '<S20>/Subtract'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = (-t - localDW->UnitDelay_DSTATE_m) *
    localC->Gain_m / 0.01F;

  /* Saturate: '<S20>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  if (localDW->UnitDelay_DSTATE_m > 10.0F) {
    localDW->UnitDelay_DSTATE_m = 10.0F;
  } else if (localDW->UnitDelay_DSTATE_m < -10.0F) {
    localDW->UnitDelay_DSTATE_m = -10.0F;
  }

  /* End of Saturate: '<S20>/Saturation' */

  /* Sum: '<S10>/Add' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_l = (rtb_Product_j + localDW->UnitDelay_DSTATE_p) +
    localDW->UnitDelay_DSTATE_m;

  /* Saturate: '<S10>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_l > 15.0F) {
    localDW->UnitDelay_DSTATE_l = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE_l < -15.0F) {
    localDW->UnitDelay_DSTATE_l = -15.0F;
  } else {
    localDW->UnitDelay_DSTATE_l = localDW->UnitDelay1_DSTATE_l;
  }

  /* End of Saturate: '<S10>/Saturation' */

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion2'
   */
  rty_body_vel->body_vel_x = (int16_T)(rtb_Sum_p < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-rtb_Sum_p : (int32_T)(int16_T)(uint16_T)rtb_Sum_p);
  rty_body_vel->body_vel_y = (int16_T)(tmp_3 < 0.0F ? (int32_T)(int16_T)
    -(int16_T)(uint16_T)-tmp_3 : (int32_T)(int16_T)(uint16_T)tmp_3);

  /* DataTypeConversion: '<S3>/Data Type Conversion1' */
  rtb_Sum_p = floorf(absxk);
  if (rtIsNaNF(rtb_Sum_p)) {
    k = 0;
  } else {
    k = (int32_T)fmodf(rtb_Sum_p, 65536.0F);
  }

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion1'
   */
  rty_body_vel->body_vel_z = (int16_T)(k < 0 ? (int32_T)(int16_T)-(int16_T)
    (uint16_T)-(real32_T)k : k);

  /* DataTypeConversion: '<S3>/Data Type Conversion3' incorporates:
   *  UnitDelay: '<S10>/Unit Delay'
   */
  rtb_Sum_p = floorf(localDW->UnitDelay_DSTATE_l);
  if (rtIsNaNF(rtb_Sum_p)) {
    k = 0;
  } else {
    k = (int32_T)fmodf(rtb_Sum_p, 65536.0F);
  }

  /* BusCreator: '<S3>/Bus Creator' incorporates:
   *  DataTypeConversion: '<S3>/Data Type Conversion3'
   */
  rty_body_vel->body_vel_yaw = (int16_T)(k < 0 ? (int32_T)(int16_T)-(int16_T)
    (uint16_T)-(real32_T)k : (int32_T)(int16_T)k);

  /* MATLAB Function: '<S4>/MATLAB Function3' incorporates:
   *  SignalConversion generated from: '<S24>/ SFunction '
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

    rtb_body_vel_z = (int16_T)tmp_0;
  } else {
    rtb_body_vel_z = (int16_T)k;
  }

  if (tmp_2 < 0) {
    k = -tmp_2;
    if (-tmp_2 > 32767) {
      k = 32767;
    }

    y_idx_1 = (int16_T)k;
  } else {
    y_idx_1 = (int16_T)tmp_2;
  }

  if (tmp_1 < 0) {
    k = -tmp_1;
    if (-tmp_1 > 32767) {
      k = 32767;
    }

    y_idx_2 = (int16_T)k;
  } else {
    y_idx_2 = (int16_T)tmp_1;
  }

  if (sqrtf((real32_T)rtb_body_vel_z * (real32_T)rtb_body_vel_z + (real32_T)
            y_idx_1 * (real32_T)y_idx_1) < 5.0F) {
    tmp = localDW->center_stable_cnt + 1U;
    if (localDW->center_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->center_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->center_stable_cnt = 0U;
  }

  if (y_idx_2 < 5) {
    tmp = localDW->alt_stable_cnt + 1U;
    if (localDW->alt_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->alt_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->alt_stable_cnt = 0U;
  }

  if (t < 5.0F) {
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

  /* Update for UnitDelay: '<S8>/Unit Delay' */
  localDW->UnitDelay_DSTATE = error_idx_1;

  /* Update for Memory: '<S14>/Memory' */
  localDW->Memory_PreviousInput = scale;

  /* Update for Memory: '<S11>/Memory' */
  localDW->Memory_PreviousInput_b = error_idx_0;

  /* Update for UnitDelay: '<S9>/Unit Delay' */
  localDW->UnitDelay_DSTATE_m = absxk;

  /* Update for Memory: '<S17>/Memory' */
  localDW->Memory_PreviousInput_i = rtu_radar_data->radar_posz;

  /* Update for Memory: '<S20>/Memory' incorporates:
   *  Gain: '<S3>/Gain'
   */
  localDW->Memory_PreviousInput_d = -t;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
