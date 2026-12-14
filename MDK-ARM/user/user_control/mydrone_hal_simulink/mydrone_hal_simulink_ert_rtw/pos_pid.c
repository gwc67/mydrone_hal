/*
 * File: pos_pid.c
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

#include "rtwtypes.h"
#include "pos_pid.h"
#include <math.h>
#include "mydrone_hal_simulink_private.h"
#include "rt_nonfinite.h"
#include "mydrone_hal_simulink.h"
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

/* Output and update for action system: '<S3>/POS_PID ' */
void pos_pid(int16_T rtu_radar_data, real32_T rtu_radar_data_h, real32_T
             rtu_radar_data_b, real32_T rtu_radar_data_a, real32_T
             rtu_radar_data_d, int16_T rtu_radar_data_k, int16_T
             rtu_radar_data_e, int16_T rtu_target, int16_T rtu_target_k, int16_T
             rtu_target_f, int16_T rtu_target_fr, int16_T rty_body_vel[2],
             int16_T *rty_body_vel_h, int16_T *rty_body_vel_b, boolean_T
             *rty_center_stable, boolean_T *rty_alt_stable, boolean_T
             *rty_yaw_stable, DW_pos_pid_T *localDW)
{
  int32_T k;
  int32_T tmp_0;
  int32_T tmp_1;
  int32_T tmp_2;
  real32_T absxk;
  real32_T error_idx_0;
  real32_T error_idx_1;
  real32_T scale;
  real32_T t;
  real32_T tmp_3;
  real32_T tmp_4;
  real32_T y;
  uint32_T tmp;
  int16_T rtb_TmpSignalConversionAtSFun_j[2];
  int16_T rtb_Subtract_lr;
  int16_T y_idx_1;
  int16_T y_idx_2;
  boolean_T b_p;
  boolean_T exitg1;
  boolean_T p;

  /* SignalConversion generated from: '<S77>/ SFunction ' incorporates:
   *  MATLAB Function: '<S58>/MATLAB Function'
   */
  rtb_TmpSignalConversionAtSFun_j[0] = rtu_target_k;
  rtb_TmpSignalConversionAtSFun_j[1] = rtu_target_f;

  /* MATLAB Function: '<S58>/MATLAB Function' incorporates:
   *  SignalConversion generated from: '<S77>/ SFunction '
   * */
  p = false;
  b_p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!(rtb_TmpSignalConversionAtSFun_j[k] == localDW->last_target_point[k]))
    {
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
    error_idx_1 = (real32_T)rtu_target_k - localDW->last_target_point[0];
    error_idx_0 = error_idx_1;
    absxk = fabsf(error_idx_1);
    if (absxk > 1.29246971E-26F) {
      y = 1.0F;
      scale = absxk;
    } else {
      t = absxk / 1.29246971E-26F;
      y = t * t;
    }

    localDW->start_point[1] = localDW->last_target_point[1];
    error_idx_1 = (real32_T)rtu_target_f - localDW->last_target_point[1];
    absxk = fabsf(error_idx_1);
    if (absxk > scale) {
      t = scale / absxk;
      y = y * t * t + 1.0F;
      scale = absxk;
    } else {
      t = absxk / scale;
      y += t * t;
    }

    y = scale * sqrtf(y);
    if (y > 2.22044605E-16F) {
      localDW->theta_1_c = rt_atan2f_snf(error_idx_1, error_idx_0);
      localDW->modulus = error_idx_0 * error_idx_0 + error_idx_1 * error_idx_1;
      localDW->modulus = sqrtf(localDW->modulus);
    }

    localDW->last_target_point[0] = rtu_target_k;
    localDW->last_target_point[1] = rtu_target_f;
  }

  error_idx_0 = (real32_T)rtu_radar_data_k - localDW->start_point[0];
  error_idx_1 = (real32_T)rtu_radar_data_e - localDW->start_point[1];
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

  /* Saturate: '<S69>/Saturation' incorporates:
   *  Constant: '<S57>/Constant2'
   *  Constant: '<S57>/Constant8'
   *  Product: '<S69>/Product'
   *  Sum: '<S62>/Sum'
   *  Sum: '<S62>/Sum1'
   *  Sum: '<S69>/Add'
   *  UnitDelay: '<S62>/Unit Delay'
   *  UnitDelay: '<S62>/Unit Delay1'
   *  UnitDelay: '<S69>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_g += (0.0F - scale) * 0.01F +
    (localDW->UnitDelay_DSTATE - localDW->UnitDelay1_DSTATE);

  /* Saturate: '<S69>/Saturation' */
  if (localDW->UnitDelay_DSTATE_g > paralle_integrator_max) {
    /* Saturate: '<S69>/Saturation' */
    localDW->UnitDelay_DSTATE_g = paralle_integrator_max;
  } else if (localDW->UnitDelay_DSTATE_g < -paralle_integrator_max) {
    /* Saturate: '<S69>/Saturation' */
    localDW->UnitDelay_DSTATE_g = -paralle_integrator_max;
  }

  /* End of Saturate: '<S69>/Saturation' */

  /* Sum: '<S62>/Add' incorporates:
   *  Constant: '<S57>/Constant10'
   *  Constant: '<S57>/Constant2'
   *  Constant: '<S57>/Constant8'
   *  Gain: '<S68>/Gain'
   *  Memory: '<S68>/Memory'
   *  Product: '<S68>/Divide'
   *  Sum: '<S62>/Sum1'
   *  Sum: '<S68>/Subtract'
   *  UnitDelay: '<S62>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE = (scale - localDW->Memory_PreviousInput) * -0.0F /
    0.01F + ((0.0F - scale) + localDW->UnitDelay_DSTATE_g);

  /* Saturate: '<S62>/Saturation' incorporates:
   *  UnitDelay: '<S62>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE > 15.0F) {
    /* Saturate: '<S62>/Saturation' */
    localDW->UnitDelay_DSTATE = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE < -15.0F) {
    /* Saturate: '<S62>/Saturation' */
    localDW->UnitDelay_DSTATE = -15.0F;
  } else {
    /* Saturate: '<S62>/Saturation' */
    localDW->UnitDelay_DSTATE = localDW->UnitDelay1_DSTATE;
  }

  /* End of Saturate: '<S62>/Saturation' */

  /* Sum: '<S61>/Sum1' incorporates:
   *  MATLAB Function: '<S58>/MATLAB Function'
   */
  error_idx_1 = localDW->modulus - error_idx_0;

  /* Saturate: '<S66>/Saturation' incorporates:
   *  Constant: '<S57>/Constant2'
   *  Product: '<S66>/Product'
   *  Sum: '<S61>/Sum'
   *  Sum: '<S66>/Add'
   *  UnitDelay: '<S61>/Unit Delay'
   *  UnitDelay: '<S61>/Unit Delay1'
   *  UnitDelay: '<S66>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_e += error_idx_1 * 0.01F +
    (localDW->UnitDelay_DSTATE_gs - localDW->UnitDelay1_DSTATE_n);

  /* Saturate: '<S66>/Saturation' */
  if (localDW->UnitDelay_DSTATE_e > paralle_integrator_max) {
    /* Saturate: '<S66>/Saturation' */
    localDW->UnitDelay_DSTATE_e = paralle_integrator_max;
  } else if (localDW->UnitDelay_DSTATE_e < -paralle_integrator_max) {
    /* Saturate: '<S66>/Saturation' */
    localDW->UnitDelay_DSTATE_e = -paralle_integrator_max;
  }

  /* End of Saturate: '<S66>/Saturation' */

  /* Sum: '<S61>/Add' incorporates:
   *  Constant: '<S57>/Constant10'
   *  Constant: '<S57>/Constant2'
   *  Gain: '<S65>/Gain'
   *  Memory: '<S65>/Memory'
   *  Product: '<S65>/Divide'
   *  Product: '<S67>/Product'
   *  Sum: '<S65>/Subtract'
   */
  localDW->UnitDelay1_DSTATE_n = (error_idx_0 - localDW->Memory_PreviousInput_b)
    * -0.0F / 0.01F + (error_idx_1 + localDW->UnitDelay_DSTATE_e);

  /* Saturate: '<S61>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_n > 10.0F) {
    localDW->UnitDelay_DSTATE_gs = 10.0F;
  } else if (localDW->UnitDelay1_DSTATE_n < -10.0F) {
    localDW->UnitDelay_DSTATE_gs = -10.0F;
  } else {
    localDW->UnitDelay_DSTATE_gs = localDW->UnitDelay1_DSTATE_n;
  }

  /* End of Saturate: '<S61>/Saturation' */

  /* SignalConversion: '<S57>/Signal Conversion' incorporates:
   *  UnitDelay: '<S61>/Unit Delay'
   */
  vel[0] = localDW->UnitDelay_DSTATE;
  vel[1] = localDW->UnitDelay_DSTATE_gs;

  /* MATLAB Function: '<S57>/MATLAB Function1' */
  error_idx_1 = sinf(1.57079637F - theta_1);
  absxk = cosf(1.57079637F - theta_1);
  world_vel[0] = absxk * vel[0] + error_idx_1 * vel[1];
  world_vel[1] = -error_idx_1 * vel[0] + absxk * vel[1];

  /* MATLAB Function: '<S57>/MATLAB Function2' incorporates:
   *  MATLAB Function: '<S58>/MATLAB Function4'
   *  SignalConversion generated from: '<S60>/ SFunction '
   */
  error_idx_1 = rtu_radar_data_d * rtu_radar_data_d;
  y = error_idx_1 * 2.0F;
  t = 2.0F * rtu_radar_data_b * rtu_radar_data_a;
  tmp_4 = 2.0F * rtu_radar_data_h * rtu_radar_data_d;
  absxk = rtu_radar_data_a * rtu_radar_data_a;

  /* DataTypeConversion: '<S57>/Data Type Conversion2' incorporates:
   *  MATLAB Function: '<S57>/MATLAB Function2'
   *  SignalConversion generated from: '<S60>/ SFunction '
   */
  tmp_3 = floorf(((1.0F - absxk * 2.0F) - y) * world_vel[0] + (t + tmp_4) *
                 world_vel[1]);
  if (rtIsNaNF(tmp_3) || rtIsInfF(tmp_3)) {
    tmp_3 = 0.0F;
  } else {
    tmp_3 = fmodf(tmp_3, 65536.0F);
  }

  rty_body_vel[0] = (int16_T)(tmp_3 < 0.0F ? (int32_T)(int16_T)-(int16_T)
    (uint16_T)-tmp_3 : (int32_T)(int16_T)(uint16_T)tmp_3);
  y = floorf(((1.0F - rtu_radar_data_b * rtu_radar_data_b * 2.0F) - y) *
             world_vel[1] + (t - tmp_4) * world_vel[0]);
  if (rtIsNaNF(y) || rtIsInfF(y)) {
    y = 0.0F;
  } else {
    y = fmodf(y, 65536.0F);
  }

  rty_body_vel[1] = (int16_T)(y < 0.0F ? (int32_T)(int16_T)-(int16_T)(uint16_T)
    -y : (int32_T)(int16_T)(uint16_T)y);

  /* End of DataTypeConversion: '<S57>/Data Type Conversion2' */

  /* Sum: '<S63>/Sum1' */
  rtb_Subtract_lr = (int16_T)(rtu_target - rtu_radar_data);

  /* Sum: '<S63>/Sum' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   *  UnitDelay: '<S63>/Unit Delay1'
   */
  t = localDW->UnitDelay_DSTATE_m - localDW->UnitDelay1_DSTATE_a;

  /* UnitDelay: '<S72>/Unit Delay' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = localDW->UnitDelay_DSTATE_c;

  /* Saturate: '<S72>/Saturation' incorporates:
   *  Constant: '<S57>/Constant2'
   *  Product: '<S72>/Product'
   *  Sum: '<S72>/Add'
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_c = ((real32_T)rtb_Subtract_lr * 0.01F + t) +
    localDW->UnitDelay_DSTATE_m;

  /* Saturate: '<S72>/Saturation' */
  if (localDW->UnitDelay_DSTATE_c > 15.0F) {
    /* Saturate: '<S72>/Saturation' */
    localDW->UnitDelay_DSTATE_c = 15.0F;
  } else if (localDW->UnitDelay_DSTATE_c < -15.0F) {
    /* Saturate: '<S72>/Saturation' */
    localDW->UnitDelay_DSTATE_c = -15.0F;
  }

  /* End of Saturate: '<S72>/Saturation' */

  /* Product: '<S73>/Product' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = rtb_Subtract_lr;

  /* Sum: '<S63>/Add' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   *  UnitDelay: '<S63>/Unit Delay1'
   */
  localDW->UnitDelay1_DSTATE_a = localDW->UnitDelay_DSTATE_m +
    localDW->UnitDelay_DSTATE_c;

  /* Saturate: '<S63>/Saturation' incorporates:
   *  UnitDelay: '<S63>/Unit Delay1'
   */
  if (localDW->UnitDelay1_DSTATE_a > 15.0F) {
    t = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE_a < -15.0F) {
    t = -15.0F;
  } else {
    t = localDW->UnitDelay1_DSTATE_a;
  }

  /* End of Saturate: '<S63>/Saturation' */

  /* DataTypeConversion: '<S57>/Data Type Conversion1' */
  y = floorf(t);
  if (rtIsNaNF(y)) {
    k = 0;
  } else {
    k = (int32_T)fmodf(y, 65536.0F);
  }

  *rty_body_vel_h = (int16_T)(k < 0 ? (int32_T)(int16_T)-(int16_T)(uint16_T)
    -(real32_T)k : k);

  /* End of DataTypeConversion: '<S57>/Data Type Conversion1' */

  /* MATLAB Function: '<S58>/MATLAB Function4' incorporates:
   *  MATLAB Function: '<S57>/MATLAB Function2'
   *  SignalConversion generated from: '<S60>/ SFunction '
   */
  absxk = (real32_T)rtu_target_fr - rt_atan2f_snf((rtu_radar_data_h *
    rtu_radar_data_d + rtu_radar_data_b * rtu_radar_data_a) * 2.0F, 1.0F -
    (absxk + error_idx_1) * 2.0F) * 57.2957802F;
  if (absxk > 180.0F) {
    absxk -= 360.0F;
  } else if (absxk < -180.0F) {
    absxk += 360.0F;
  }

  /* Sum: '<S64>/Sum1' incorporates:
   *  Constant: '<S57>/Constant12'
   *  Gain: '<S57>/Gain'
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = 0.0F - (-absxk);

  /* Saturate: '<S75>/Saturation' incorporates:
   *  Constant: '<S57>/Constant2'
   *  Product: '<S75>/Product'
   *  Sum: '<S64>/Sum'
   *  Sum: '<S75>/Add'
   *  UnitDelay: '<S63>/Unit Delay'
   *  UnitDelay: '<S64>/Unit Delay'
   *  UnitDelay: '<S64>/Unit Delay1'
   *  UnitDelay: '<S75>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_p += localDW->UnitDelay_DSTATE_m * 0.01F +
    (localDW->UnitDelay_DSTATE_l - localDW->UnitDelay1_DSTATE_l);

  /* Saturate: '<S75>/Saturation' */
  if (localDW->UnitDelay_DSTATE_p > 15.0F) {
    /* Saturate: '<S75>/Saturation' */
    localDW->UnitDelay_DSTATE_p = 15.0F;
  } else if (localDW->UnitDelay_DSTATE_p < -15.0F) {
    /* Saturate: '<S75>/Saturation' */
    localDW->UnitDelay_DSTATE_p = -15.0F;
  }

  /* End of Saturate: '<S75>/Saturation' */

  /* Product: '<S76>/Product' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   */
  error_idx_1 = localDW->UnitDelay_DSTATE_m;

  /* Memory: '<S74>/Memory' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = localDW->Memory_PreviousInput_d;

  /* Product: '<S74>/Divide' incorporates:
   *  Constant: '<S57>/Constant2'
   *  Constant: '<S57>/Constant9'
   *  Gain: '<S57>/Gain'
   *  Gain: '<S74>/Gain'
   *  Sum: '<S74>/Subtract'
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay_DSTATE_m = (-absxk - localDW->UnitDelay_DSTATE_m) * -0.0F /
    0.01F;

  /* Sum: '<S64>/Add' incorporates:
   *  UnitDelay: '<S63>/Unit Delay'
   */
  localDW->UnitDelay1_DSTATE_l = (error_idx_1 + localDW->UnitDelay_DSTATE_p) +
    localDW->UnitDelay_DSTATE_m;

  /* Saturate: '<S64>/Saturation' */
  if (localDW->UnitDelay1_DSTATE_l > 15.0F) {
    localDW->UnitDelay_DSTATE_l = 15.0F;
  } else if (localDW->UnitDelay1_DSTATE_l < -15.0F) {
    localDW->UnitDelay_DSTATE_l = -15.0F;
  } else {
    localDW->UnitDelay_DSTATE_l = localDW->UnitDelay1_DSTATE_l;
  }

  /* End of Saturate: '<S64>/Saturation' */

  /* DataTypeConversion: '<S57>/Data Type Conversion3' incorporates:
   *  UnitDelay: '<S64>/Unit Delay'
   */
  error_idx_1 = floorf(localDW->UnitDelay_DSTATE_l);
  if (rtIsNaNF(error_idx_1)) {
    k = 0;
  } else {
    k = (int32_T)fmodf(error_idx_1, 65536.0F);
  }

  *rty_body_vel_b = (int16_T)(k < 0 ? (int32_T)(int16_T)-(int16_T)(uint16_T)
    -(real32_T)k : (int32_T)(int16_T)k);

  /* End of DataTypeConversion: '<S57>/Data Type Conversion3' */

  /* MATLAB Function: '<S58>/MATLAB Function3' incorporates:
   *  Constant: '<S58>/Constant13'
   *  SignalConversion generated from: '<S78>/ SFunction '
   *  Switch: '<S58>/Switch'
   */
  k = rtu_radar_data_k - rtu_target_k;
  if (k > 32767) {
    k = 32767;
  } else if (k < -32768) {
    k = -32768;
  }

  tmp_2 = rtu_radar_data_e - rtu_target_f;
  if (tmp_2 > 32767) {
    tmp_2 = 32767;
  } else if (tmp_2 < -32768) {
    tmp_2 = -32768;
  }

  tmp_1 = rtu_radar_data - rtu_target;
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

    rtb_Subtract_lr = (int16_T)tmp_0;
  } else {
    rtb_Subtract_lr = (int16_T)k;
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

  if (sqrtf((real32_T)rtb_Subtract_lr * (real32_T)rtb_Subtract_lr + (real32_T)
            y_idx_1 * (real32_T)y_idx_1) < 5.0F) {
    tmp = localDW->center_stable_cnt + 1U;
    if (localDW->center_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->center_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->center_stable_cnt = 0U;
  }

  *rty_center_stable = (localDW->center_stable_cnt >= 5);
  if (y_idx_2 < 5) {
    tmp = localDW->alt_stable_cnt + 1U;
    if (localDW->alt_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->alt_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->alt_stable_cnt = 0U;
  }

  *rty_alt_stable = (localDW->alt_stable_cnt >= 5);
  if (absxk < 5.0F) {
    tmp = localDW->yaw_stable_cnt + 1U;
    if (localDW->yaw_stable_cnt + 1U > 255U) {
      tmp = 255U;
    }

    localDW->yaw_stable_cnt = (uint8_T)tmp;
  } else {
    localDW->yaw_stable_cnt = 0U;
  }

  *rty_yaw_stable = (localDW->yaw_stable_cnt >= 5);

  /* End of MATLAB Function: '<S58>/MATLAB Function3' */

  /* Update for Memory: '<S68>/Memory' */
  localDW->Memory_PreviousInput = scale;

  /* Update for Memory: '<S65>/Memory' */
  localDW->Memory_PreviousInput_b = error_idx_0;

  /* Update for UnitDelay: '<S63>/Unit Delay' */
  localDW->UnitDelay_DSTATE_m = t;

  /* Update for Memory: '<S71>/Memory' */
  localDW->Memory_PreviousInput_i = rtu_radar_data;

  /* Update for Memory: '<S74>/Memory' incorporates:
   *  Gain: '<S57>/Gain'
   */
  localDW->Memory_PreviousInput_d = -absxk;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
