/*
 * File: mydrone_hal_simulink.c
 *
 * Code generated for Simulink model 'mydrone_hal_simulink'.
 *
 * Model version                  : 1.44
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Fri Dec 11 17:57:17 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "mydrone_hal_simulink.h"
#include "rtwtypes.h"
#include <string.h>
#include <math.h>
#include "math.h"

/* Named constants for Chart: '<S1>/vel_sensor_task' */
#define mydro_IN_trust_both_radar_anoof ((uint8_T)4U)
#define mydrone_hal__IN_only_anoof_task ((uint8_T)2U)
#define mydrone_hal__IN_only_radar_task ((uint8_T)3U)
#define mydrone_hal_si_IN_both_no_trust ((uint8_T)1U)

/* Exported block signals */
real32_T vel[2];                       /* '<S1>/Signal Conversion' */
real32_T world_vel[2];                 /* '<S1>/MATLAB Function1' */
real32_T theta_1;                      /* '<S1>/MATLAB Function' */

/* Invariant block signals (default storage) */
const ConstB_mydrone_hal_simulink_T mydrone_hal_simulink_ConstB = {
  -1.0F,                               /* '<S60>/Gain' */
  -1.0F,                               /* '<S63>/Gain' */
  -1.0F                                /* '<S66>/Gain' */
};

/* Constant parameters (default storage) */
const ConstP_mydrone_hal_simulink_T mydrone_hal_simulink_ConstP = {
  /* Computed Parameter: Constant3_Value
   * Referenced by: '<S1>/Constant3'
   */
  { 0.15F, 0.0F, 0.0F, 0.0F, 0.0F, 0.15F, 0.0F, 0.0F, 0.0F, 0.0F, 0.1F, 0.0F,
    0.0F, 0.0F, 0.0F, 0.1F },

  /* Computed Parameter: Constant4_Value
   * Referenced by: '<S1>/Constant4'
   */
  { 0.3F, 0.0F, 0.0F, 0.0F, 0.0F, 0.3F, 0.0F, 0.0F, 0.0F, 0.0F, 0.1F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.1F },

  /* Computed Parameter: Constant5_Value
   * Referenced by: '<S1>/Constant5'
   */
  { 0.1F, 0.0F, 0.0F, 0.0F, 0.0F, 0.1F, 0.0F, 0.0F, 0.0F, 0.0F, 0.3F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.3F },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S3>/A'
   *   '<S3>/G'
   */
  { 1.0F, 0.0F, 0.0F, 1.0F },

  /* Computed Parameter: C_Value
   * Referenced by: '<S3>/C'
   */
  { 1.0F, 0.0F, 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 1.0F },

  /* Computed Parameter: Q_Value
   * Referenced by: '<S3>/Q'
   */
  { 0.1F, 0.0F, 0.0F, 0.1F }
};

/* Block signals (default storage) */
B_mydrone_hal_simulink_T mydrone_hal_simulink_B;

/* Block states (default storage) */
DW_mydrone_hal_simulink_T mydrone_hal_simulink_DW;

/* External inputs (root inport signals with default storage) */
ExtU_mydrone_hal_simulink_T mydrone_hal_simulink_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_mydrone_hal_simulink_T mydrone_hal_simulink_Y;

/* Real-time model */
static RT_MODEL_mydrone_hal_simulink_T mydrone_hal_simulink_M_;
RT_MODEL_mydrone_hal_simulink_T *const mydrone_hal_simulink_M =
  &mydrone_hal_simulink_M_;
extern real32_T rt_atan2f_snf(real32_T u0, real32_T u1);

/* Forward declaration for local functions */
static void mydrone_hal_simulink_mrdiv_h(real32_T A[8], const real32_T B[16]);
static real_T rtGetNaN(void);
static real32_T rtGetNaNF(void);

/*===========*
 * Constants *
 *===========*/
#define RT_PI                          3.14159265358979323846
#define RT_PIF                         3.1415927F
#define RT_LN_10                       2.30258509299404568402
#define RT_LN_10F                      2.3025851F
#define RT_LOG10E                      0.43429448190325182765
#define RT_LOG10EF                     0.43429449F
#define RT_E                           2.7182818284590452354
#define RT_EF                          2.7182817F

/*
 * UNUSED_PARAMETER(x)
 *   Used to specify that a function parameter (argument) is required but not
 *   accessed by the function body.
 */
#ifndef UNUSED_PARAMETER
#if defined(__LCC__)
#define UNUSED_PARAMETER(x)                                      /* do nothing */
#else

/*
 * This is the semi-ANSI standard way of indicating that an
 * unused function parameter is required.
 */
#define UNUSED_PARAMETER(x)            (void) (x)
#endif
#endif

extern real_T rtInf;
extern real_T rtMinusInf;
extern real_T rtNaN;
extern real32_T rtInfF;
extern real32_T rtMinusInfF;
extern real32_T rtNaNF;
static boolean_T rtIsInf(real_T value);
static boolean_T rtIsInfF(real32_T value);
static boolean_T rtIsNaN(real_T value);
static boolean_T rtIsNaNF(real32_T value);
real_T rtNaN = -(real_T)NAN;
real_T rtInf = (real_T)INFINITY;
real_T rtMinusInf = -(real_T)INFINITY;
real32_T rtNaNF = -(real32_T)NAN;
real32_T rtInfF = (real32_T)INFINITY;
real32_T rtMinusInfF = -(real32_T)INFINITY;

/* Return rtNaN needed by the generated code. */
static real_T rtGetNaN(void)
{
  return rtNaN;
}

/* Return rtNaNF needed by the generated code. */
static real32_T rtGetNaNF(void)
{
  return rtNaNF;
}

/* Test if value is infinite */
static boolean_T rtIsInf(real_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if single-precision value is infinite */
static boolean_T rtIsInfF(real32_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if value is not a number */
static boolean_T rtIsNaN(real_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Test if single-precision value is not a number */
static boolean_T rtIsNaNF(real32_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Function for MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' */
static void mydrone_hal_simulink_mrdiv_h(real32_T A[8], const real32_T B[16])
{
  int32_T d_j;
  int32_T jAcol;
  int32_T jBcol;
  int32_T jj;
  int32_T kBcol;
  real32_T b_A[16];
  real32_T smax;
  int8_T ipiv[4];
  memcpy(&b_A[0], &B[0], sizeof(real32_T) << 4U);
  ipiv[0] = 1;
  ipiv[1] = 2;
  ipiv[2] = 3;
  ipiv[3] = 4;
  for (d_j = 0; d_j < 3; d_j++) {
    int32_T jA;
    jj = d_j * 5;
    jAcol = 5 - d_j;
    kBcol = 0;
    smax = fabsf(b_A[jj]);
    for (jBcol = 2; jBcol < jAcol; jBcol++) {
      real32_T s;
      s = fabsf(b_A[(jj + jBcol) - 1]);
      if (s > smax) {
        kBcol = jBcol - 1;
        smax = s;
      }
    }

    if (b_A[jj + kBcol] != 0.0F) {
      if (kBcol != 0) {
        jBcol = d_j + kBcol;
        ipiv[d_j] = (int8_T)(jBcol + 1);
        smax = b_A[d_j];
        b_A[d_j] = b_A[jBcol];
        b_A[jBcol] = smax;
        smax = b_A[d_j + 4];
        b_A[d_j + 4] = b_A[jBcol + 4];
        b_A[jBcol + 4] = smax;
        smax = b_A[d_j + 8];
        b_A[d_j + 8] = b_A[jBcol + 8];
        b_A[jBcol + 8] = smax;
        smax = b_A[d_j + 12];
        b_A[d_j + 12] = b_A[jBcol + 12];
        b_A[jBcol + 12] = smax;
      }

      jAcol = (jj - d_j) + 4;
      for (jBcol = jj + 2; jBcol <= jAcol; jBcol++) {
        b_A[jBcol - 1] /= b_A[jj];
      }
    }

    kBcol = 2 - d_j;
    jA = jj + 6;
    for (jBcol = 0; jBcol <= kBcol; jBcol++) {
      smax = b_A[((jBcol << 2) + jj) + 4];
      if (smax != 0.0F) {
        int32_T c;
        c = (jA - d_j) + 2;
        for (jAcol = jA; jAcol <= c; jAcol++) {
          b_A[jAcol - 1] += b_A[((jj + jAcol) - jA) + 1] * -smax;
        }
      }

      jA += 4;
    }
  }

  for (d_j = 0; d_j < 4; d_j++) {
    jBcol = d_j << 1;
    jAcol = d_j << 2;
    for (jj = 0; jj < d_j; jj++) {
      kBcol = jj << 1;
      smax = b_A[jj + jAcol];
      if (smax != 0.0F) {
        A[jBcol] -= smax * A[kBcol];
        A[jBcol + 1] -= A[kBcol + 1] * smax;
      }
    }

    smax = 1.0F / b_A[d_j + jAcol];
    A[jBcol] *= smax;
    A[jBcol + 1] *= smax;
  }

  for (d_j = 3; d_j >= 0; d_j--) {
    jBcol = d_j << 1;
    jAcol = (d_j << 2) - 1;
    for (jj = d_j + 2; jj < 5; jj++) {
      kBcol = (jj - 1) << 1;
      smax = b_A[jj + jAcol];
      if (smax != 0.0F) {
        A[jBcol] -= smax * A[kBcol];
        A[jBcol + 1] -= A[kBcol + 1] * smax;
      }
    }
  }

  for (jj = 2; jj >= 0; jj--) {
    int8_T ipiv_0;
    ipiv_0 = ipiv[jj];
    if (jj + 1 != ipiv_0) {
      jBcol = jj << 1;
      smax = A[jBcol];
      d_j = (ipiv_0 - 1) << 1;
      A[jBcol] = A[d_j];
      A[d_j] = smax;
      smax = A[jBcol + 1];
      A[jBcol + 1] = A[d_j + 1];
      A[d_j + 1] = smax;
    }
  }
}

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

/* Model step function for TID0 */
void mydrone_hal_simulink_step0(void)  /* Sample time: [0.001s, 0.0s] */
{
  /* Outport: '<Root>/b' incorporates:
   *  Inport: '<Root>/a'
   */
  mydrone_hal_simulink_Y.b = mydrone_hal_simulink_U.a;
}

/* Model step function for TID1 */
void mydrone_hal_simulink_step1(void)  /* Sample time: [0.01s, 0.0s] */
{
  int32_T i;
  int32_T rtb_Add1_tmp;
  int32_T rtb_Add_lx_tmp;
  int32_T rtb_Product3_tmp;
  int32_T rtb_Product_n_tmp;
  real32_T rtb_Add1[16];
  real32_T rtb_MultiportSwitch[16];
  real32_T rtb_Product3[16];
  real32_T NRinv[8];
  real32_T rtb_Add_a[8];
  real32_T rtb_M[8];
  real32_T rtb_Product2[8];
  real32_T Abar[4];
  real32_T Abar_0[4];
  real32_T Abar_1[4];
  real32_T rtb_M_0[4];
  real32_T rtb_Product_b[4];
  real32_T rtb_Z[4];
  real32_T rtb_TmpSignalConversionAtSFunct[2];
  real32_T Product2_idx_0;
  real32_T Product2_idx_1;
  real32_T Product3_idx_0;
  real32_T Product3_idx_1;
  real32_T error_idx_0;
  real32_T rtb_Sum_k;
  real32_T scale;
  real32_T t;
  int8_T b_I[4];
  boolean_T exitg1;
  boolean_T rtb_AND;
  boolean_T rtb_NOT;
  boolean_T tmp;
  boolean_T tmp_0;

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Logic: '<S1>/AND' incorporates:
   *  Inport: '<Root>/In12'
   *  Inport: '<Root>/In6'
   */
  rtb_AND = (mydrone_hal_simulink_U.of1_state &&
             mydrone_hal_simulink_U.of_work_status);

  /* Logic: '<S1>/NOT' incorporates:
   *  Inport: '<Root>/In5'
   */
  rtb_NOT = !mydrone_hal_simulink_U.vel_lost;

  /* Chart: '<S1>/vel_sensor_task' */
  if (mydrone_hal_simulink_DW.is_active_c3_mydrone_hal_simuli == 0) {
    mydrone_hal_simulink_DW.is_active_c3_mydrone_hal_simuli = 1U;
    mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
      mydro_IN_trust_both_radar_anoof;
    mydrone_hal_simulink_B.R_state = 1U;
  } else {
    switch (mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink) {
     case mydrone_hal_si_IN_both_no_trust:
      if (rtb_NOT && (!rtb_AND)) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal__IN_only_radar_task;
      } else if (rtb_NOT && rtb_AND) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydro_IN_trust_both_radar_anoof;
        mydrone_hal_simulink_B.R_state = 1U;
      } else if ((!rtb_NOT) && rtb_AND) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal__IN_only_anoof_task;
      } else {
        mydrone_hal_simulink_B.R_state = 1U;
      }
      break;

     case mydrone_hal__IN_only_anoof_task:
      tmp = !rtb_AND;
      if ((!rtb_NOT) && tmp) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal_si_IN_both_no_trust;
      } else if (rtb_NOT && tmp) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal__IN_only_radar_task;
      } else if (rtb_NOT && rtb_AND) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydro_IN_trust_both_radar_anoof;
        mydrone_hal_simulink_B.R_state = 1U;
      } else {
        mydrone_hal_simulink_B.R_state = 2U;
      }
      break;

     case mydrone_hal__IN_only_radar_task:
      tmp = !rtb_NOT;
      if (tmp && (!rtb_AND)) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal_si_IN_both_no_trust;
      } else if (tmp && rtb_AND) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal__IN_only_anoof_task;
      } else if (rtb_NOT && rtb_AND) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydro_IN_trust_both_radar_anoof;
        mydrone_hal_simulink_B.R_state = 1U;
      } else {
        mydrone_hal_simulink_B.R_state = 0U;
      }
      break;

     default:
      /* case IN_trust_both_radar_anoof: */
      tmp = !rtb_AND;
      tmp_0 = !rtb_NOT;
      if (tmp_0 && tmp) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal_si_IN_both_no_trust;
      } else if (rtb_NOT && tmp) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal__IN_only_radar_task;
      } else if (tmp_0 && rtb_AND) {
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal__IN_only_anoof_task;
      }
      break;
    }
  }

  /* End of Chart: '<S1>/vel_sensor_task' */

  /* MultiPortSwitch: '<S1>/Multiport Switch' incorporates:
   *  Constant: '<S1>/Constant3'
   *  Constant: '<S1>/Constant4'
   *  Constant: '<S1>/Constant5'
   */
  switch (mydrone_hal_simulink_B.R_state) {
   case 0:
    memcpy(&rtb_MultiportSwitch[0],
           &mydrone_hal_simulink_ConstP.Constant4_Value[0], sizeof(real32_T) <<
           4U);
    break;

   case 1:
    memcpy(&rtb_MultiportSwitch[0],
           &mydrone_hal_simulink_ConstP.Constant3_Value[0], sizeof(real32_T) <<
           4U);
    break;

   default:
    memcpy(&rtb_MultiportSwitch[0],
           &mydrone_hal_simulink_ConstP.Constant5_Value[0], sizeof(real32_T) <<
           4U);
    break;
  }

  /* End of MultiPortSwitch: '<S1>/Multiport Switch' */

  /* Outputs for Atomic SubSystem: '<S3>/ReducedQRN' */
  /* Math: '<S31>/Transpose2' incorporates:
   *  Constant: '<S3>/H'
   *  Product: '<S31>/Product1'
   */
  for (i = 0; i < 4; i++) {
    rtb_Product_n_tmp = i << 1;
    NRinv[rtb_Product_n_tmp] = 0.0F;
    NRinv[rtb_Product_n_tmp + 1] = 0.0F;
  }

  for (i = 0; i < 8; i++) {
    error_idx_0 = NRinv[i];
    rtb_Product3[i] = error_idx_0;
    rtb_M[i] = error_idx_0;
  }

  /* End of Math: '<S31>/Transpose2' */

  /* Sum: '<S31>/Add' incorporates:
   *  Constant: '<S3>/Q'
   *  Product: '<S31>/Product1'
   */
  for (i = 0; i < 2; i++) {
    /* Product: '<S31>/Product1' incorporates:
     *  Constant: '<S3>/Q'
     */
    error_idx_0 = mydrone_hal_simulink_ConstP.Q_Value[i + 2];
    Product3_idx_0 = mydrone_hal_simulink_ConstP.Q_Value[i];
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 4; rtb_Product_n_tmp++) {
      /* Product: '<S31>/Product1' */
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 1;
      rtb_Add_a[i + rtb_Add_lx_tmp] = rtb_M[rtb_Add_lx_tmp + 1] * error_idx_0 +
        rtb_M[rtb_Add_lx_tmp] * Product3_idx_0;
    }
  }

  /* End of Sum: '<S31>/Add' */
  /* End of Outputs for SubSystem: '<S3>/ReducedQRN' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 8; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S3>/ReducedQRN' */
    /* Product: '<S31>/Product4' */
    rtb_M[i] = rtb_Product3[i];

    /* End of Outputs for SubSystem: '<S3>/ReducedQRN' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S3>/ReducedQRN' */
  for (i = 0; i < 4; i++) {
    /* Product: '<S31>/Product3' incorporates:
     *  Sum: '<S31>/Add'
     *  Sum: '<S31>/Add1'
     */
    error_idx_0 = 0.0F;
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    scale = 0.0F;
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 2; rtb_Product_n_tmp++) {
      error_idx_0 += rtb_Add_a[(i << 1) + rtb_Product_n_tmp] * 0.0F;
      Product3_idx_0 = error_idx_0;
      Product3_idx_1 = error_idx_0;
      scale = error_idx_0;
    }

    rtb_Product_n_tmp = i << 2;
    rtb_Product3[rtb_Product_n_tmp + 3] = scale;
    rtb_Product3[rtb_Product_n_tmp + 2] = Product3_idx_1;
    rtb_Product3[rtb_Product_n_tmp + 1] = Product3_idx_0;
    rtb_Product3[rtb_Product_n_tmp] = error_idx_0;

    /* End of Product: '<S31>/Product3' */

    /* Product: '<S31>/Product4' incorporates:
     *  Product: '<S31>/Product2'
     */
    rtb_Product3_tmp = i << 1;
    error_idx_0 = rtb_M[rtb_Product3_tmp + 1];
    Product3_idx_0 = rtb_M[rtb_Product3_tmp];
    for (rtb_Add_lx_tmp = 0; rtb_Add_lx_tmp < 4; rtb_Add_lx_tmp++) {
      /* Outputs for Atomic SubSystem: '<S3>/ScalarExpansionR' */
      /* Sum: '<S31>/Add1' incorporates:
       *  MATLAB Function: '<S36>/ScalarExpansion'
       *  MultiPortSwitch: '<S1>/Multiport Switch'
       */
      rtb_Add1_tmp = rtb_Product_n_tmp + rtb_Add_lx_tmp;
      rtb_Add1[rtb_Add1_tmp] = (rtb_MultiportSwitch[(rtb_Add_lx_tmp << 2) + i] +
        rtb_MultiportSwitch[rtb_Add1_tmp]) / 2.0F + ((error_idx_0 * 0.0F +
        Product3_idx_0 * 0.0F) + rtb_Product3[rtb_Add1_tmp]);

      /* End of Outputs for SubSystem: '<S3>/ScalarExpansionR' */
    }

    /* Product: '<S31>/Product2' incorporates:
     *  Constant: '<S3>/G'
     *  Product: '<S31>/Product4'
     *  Sum: '<S31>/Add'
     */
    error_idx_0 = rtb_Add_a[rtb_Product3_tmp];
    Product3_idx_0 = error_idx_0;
    Product3_idx_1 = 0.0F * error_idx_0;
    error_idx_0 = rtb_Add_a[rtb_Product3_tmp + 1];
    rtb_Product2[rtb_Product3_tmp] = 0.0F * error_idx_0 + Product3_idx_0;
    rtb_Product2[rtb_Product3_tmp + 1] = Product3_idx_1 + error_idx_0;
  }

  /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
  for (i = 0; i < 2; i++) {
    /* Math: '<S31>/Transpose1' incorporates:
     *  Constant: '<S3>/G'
     *  MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ'
     */
    Product3_idx_0 = mydrone_hal_simulink_ConstP.pooled3[i];
    Product3_idx_1 = mydrone_hal_simulink_ConstP.pooled3[i + 2];

    /* Product: '<S31>/Product' incorporates:
     *  Constant: '<S3>/G'
     *  Constant: '<S3>/Q'
     *  Math: '<S31>/Transpose1'
     */
    scale = 0.1F * Product3_idx_0 + 0.0F * Product3_idx_1;
    error_idx_0 = 0.0F * Product3_idx_0 + 0.1F * Product3_idx_1;
    rtb_Product_n_tmp = i << 1;
    rtb_Product_b[rtb_Product_n_tmp] = 0.0F * error_idx_0 + scale;
    rtb_Product_b[rtb_Product_n_tmp + 1] = 0.0F * scale + error_idx_0;
  }

  /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
  /* End of Outputs for SubSystem: '<S3>/ReducedQRN' */

  /* Delay: '<S3>/MemoryP' incorporates:
   *  Constant: '<S3>/P0'
   */
  if (mydrone_hal_simulink_DW.icLoad) {
    mydrone_hal_simulink_DW.MemoryP_DSTATE[0] = 10.0F;
    mydrone_hal_simulink_DW.MemoryP_DSTATE[1] = 0.0F;
    mydrone_hal_simulink_DW.MemoryP_DSTATE[2] = 0.0F;
    mydrone_hal_simulink_DW.MemoryP_DSTATE[3] = 10.0F;
  }

  /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
  /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Constant: '<S3>/A'
   *  Constant: '<S3>/C'
   *  Delay: '<S3>/MemoryP'
   *  Sum: '<S31>/Add1'
   */
  for (i = 0; i < 4; i++) {
    rtb_Add_lx_tmp = i << 1;
    rtb_M[rtb_Add_lx_tmp] = mydrone_hal_simulink_ConstP.C_Value[i];
    rtb_M[rtb_Add_lx_tmp + 1] = mydrone_hal_simulink_ConstP.C_Value[i + 4];
  }

  for (i = 0; i < 2; i++) {
    error_idx_0 = 0.0F;
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    scale = 0.0F;
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 2; rtb_Product_n_tmp++) {
      Product2_idx_1 = mydrone_hal_simulink_DW.MemoryP_DSTATE[(i << 1) +
        rtb_Product_n_tmp];
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 2;
      error_idx_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_lx_tmp] *
        Product2_idx_1;
      Product3_idx_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_lx_tmp + 1] *
        Product2_idx_1;
      Product3_idx_1 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_lx_tmp + 2] *
        Product2_idx_1;
      scale += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_lx_tmp + 3] *
        Product2_idx_1;
    }

    rtb_Product_n_tmp = i << 2;
    NRinv[rtb_Product_n_tmp + 3] = scale;
    NRinv[rtb_Product_n_tmp + 2] = Product3_idx_1;
    NRinv[rtb_Product_n_tmp + 1] = Product3_idx_0;
    NRinv[rtb_Product_n_tmp] = error_idx_0;
  }

  for (i = 0; i < 4; i++) {
    error_idx_0 = NRinv[i + 4];
    Product3_idx_0 = NRinv[i];
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 4; rtb_Product_n_tmp++) {
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 1;
      rtb_Product3_tmp = (rtb_Product_n_tmp << 2) + i;
      rtb_MultiportSwitch[rtb_Product3_tmp] = (rtb_M[rtb_Add_lx_tmp + 1] *
        error_idx_0 + rtb_M[rtb_Add_lx_tmp] * Product3_idx_0) +
        rtb_Add1[rtb_Product3_tmp];
    }
  }

  for (i = 0; i < 2; i++) {
    rtb_Product_n_tmp = i << 1;
    error_idx_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_n_tmp];
    Product3_idx_0 = error_idx_0;
    Product3_idx_1 = 0.0F * error_idx_0;
    error_idx_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_n_tmp + 1];
    Abar[rtb_Product_n_tmp] = 0.0F * error_idx_0 + Product3_idx_0;
    Abar[rtb_Product_n_tmp + 1] = Product3_idx_1 + error_idx_0;
  }

  /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 2; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
    /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' */
    error_idx_0 = Abar[i + 2];
    Product3_idx_0 = Abar[i];

    /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 4; rtb_Product_n_tmp++) {
      /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
      /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
      /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' incorporates:
       *  Product: '<S31>/Product2'
       */
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 1;
      rtb_Product3_tmp = rtb_Add_lx_tmp + i;
      rtb_Add_a[rtb_Product3_tmp] = (rtb_M[rtb_Add_lx_tmp + 1] * error_idx_0 +
        rtb_M[rtb_Add_lx_tmp] * Product3_idx_0) + rtb_Product2[rtb_Product3_tmp];

      /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
      /* End of Outputs for SubSystem: '<Root>/10ms_task' */
    }
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
  /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Delay: '<S3>/MemoryP'
   */
  mydrone_hal_simulink_mrdiv_h(rtb_Add_a, rtb_MultiportSwitch);
  scale = mydrone_hal_simulink_DW.MemoryP_DSTATE[0];
  Product2_idx_1 = mydrone_hal_simulink_DW.MemoryP_DSTATE[1];
  Product2_idx_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[2];
  t = mydrone_hal_simulink_DW.MemoryP_DSTATE[3];
  for (i = 0; i < 4; i++) {
    rtb_Product_n_tmp = i << 1;
    error_idx_0 = rtb_M[rtb_Product_n_tmp];
    Product3_idx_0 = scale * error_idx_0;
    Product3_idx_1 = Product2_idx_1 * error_idx_0;
    error_idx_0 = rtb_M[rtb_Product_n_tmp + 1];
    NRinv[rtb_Product_n_tmp] = Product2_idx_0 * error_idx_0 + Product3_idx_0;
    NRinv[rtb_Product_n_tmp + 1] = t * error_idx_0 + Product3_idx_1;
  }

  /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 8; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
    /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' */
    rtb_M[i] = NRinv[i];

    /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
  /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Constant: '<S3>/C'
   *  Delay: '<S3>/MemoryP'
   *  Sum: '<S31>/Add1'
   */
  mydrone_hal_simulink_mrdiv_h(rtb_M, rtb_MultiportSwitch);
  b_I[1] = 0;
  b_I[2] = 0;
  b_I[0] = 1;
  b_I[3] = 1;
  for (i = 0; i < 2; i++) {
    Product3_idx_0 = rtb_M[i + 2];
    Product3_idx_1 = rtb_M[i];
    error_idx_0 = rtb_M[i + 4];
    scale = rtb_M[i + 6];
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 2; rtb_Product_n_tmp++) {
      rtb_Product3_tmp = rtb_Product_n_tmp << 2;
      rtb_Add_lx_tmp = (rtb_Product_n_tmp << 1) + i;
      Abar[rtb_Add_lx_tmp] = (real32_T)b_I[rtb_Add_lx_tmp] -
        (((mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 1] *
           Product3_idx_0 + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp]
           * Product3_idx_1) +
          mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 2] *
          error_idx_0) + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp +
         3] * scale);
      Abar_0[rtb_Product_n_tmp + (i << 1)] = 0.0F;
    }
  }

  Product3_idx_0 = Abar[0];
  Product3_idx_1 = Abar[1];
  scale = Abar[2];
  Product2_idx_1 = Abar[3];
  for (i = 0; i < 2; i++) {
    rtb_Product_n_tmp = i << 1;
    error_idx_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_n_tmp];
    Product2_idx_0 = Product3_idx_0 * error_idx_0 + Abar_0[rtb_Product_n_tmp];
    t = Abar_0[rtb_Product_n_tmp + 1] + Product3_idx_1 * error_idx_0;
    error_idx_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_n_tmp + 1];
    Abar_0[rtb_Product_n_tmp] = scale * error_idx_0 + Product2_idx_0;
    Abar_0[rtb_Product_n_tmp + 1] = Product2_idx_1 * error_idx_0 + t;
  }

  for (i = 0; i < 4; i++) {
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 4; rtb_Product_n_tmp++) {
      error_idx_0 = rtb_Add1[(i << 2) + rtb_Product_n_tmp];
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 1;
      Product3_idx_0 += rtb_M[rtb_Add_lx_tmp] * error_idx_0;
      Product3_idx_1 += rtb_M[rtb_Add_lx_tmp + 1] * error_idx_0;
    }

    rtb_Add_lx_tmp = i << 1;
    NRinv[rtb_Add_lx_tmp + 1] = Product3_idx_1;
    NRinv[rtb_Add_lx_tmp] = Product3_idx_0;
  }

  for (i = 0; i < 2; i++) {
    error_idx_0 = Abar[i];
    Product3_idx_0 = Abar_0[0] * error_idx_0;
    Product3_idx_1 = Abar_0[1] * error_idx_0;
    error_idx_0 = Abar[i + 2];
    rtb_Product3_tmp = i << 1;
    Abar_1[rtb_Product3_tmp] = Abar_0[2] * error_idx_0 + Product3_idx_0;
    Abar_1[rtb_Product3_tmp + 1] = Abar_0[3] * error_idx_0 + Product3_idx_1;
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 4; rtb_Product_n_tmp++) {
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 1;
      error_idx_0 = rtb_M[rtb_Add_lx_tmp + i];
      Product3_idx_0 += NRinv[rtb_Add_lx_tmp] * error_idx_0;
      Product3_idx_1 += NRinv[rtb_Add_lx_tmp + 1] * error_idx_0;
    }

    rtb_M_0[rtb_Product3_tmp + 1] = Product3_idx_1;
    rtb_M_0[rtb_Product3_tmp] = Product3_idx_0;
  }

  rtb_Z[0] = Abar_1[0] + rtb_M_0[0];
  rtb_Z[1] = Abar_1[1] + rtb_M_0[1];
  rtb_Z[2] = Abar_1[2] + rtb_M_0[2];
  rtb_Z[3] = Abar_1[3] + rtb_M_0[3];

  /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 8; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
    /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' incorporates:
     *  Product: '<S31>/Product2'
     */
    NRinv[i] = rtb_Product2[i];

    /* End of Outputs for SubSystem: '<S3>/CalculatePL' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S3>/CalculatePL' */
  /* MATLAB Function: '<S11>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Constant: '<S3>/A'
   *  Constant: '<S3>/C'
   *  Product: '<S31>/Product'
   *  Product: '<S31>/Product2'
   *  Sum: '<S31>/Add1'
   */
  mydrone_hal_simulink_mrdiv_h(NRinv, rtb_Add1);
  for (i = 0; i < 2; i++) {
    Product3_idx_0 = NRinv[i + 2];
    Product3_idx_1 = NRinv[i];
    error_idx_0 = NRinv[i + 4];
    scale = NRinv[i + 6];
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 2; rtb_Product_n_tmp++) {
      rtb_Product3_tmp = rtb_Product_n_tmp << 2;
      rtb_Add_lx_tmp = (rtb_Product_n_tmp << 1) + i;
      Abar[rtb_Add_lx_tmp] = mydrone_hal_simulink_ConstP.pooled3[rtb_Add_lx_tmp]
        - (((mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 1] *
             Product3_idx_0 +
             mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp] *
             Product3_idx_1) +
            mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 2] *
            error_idx_0) + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp
           + 3] * scale);
      Abar_0[rtb_Product_n_tmp + (i << 1)] = 0.0F;
    }
  }

  Product3_idx_0 = Abar[0];
  Product3_idx_1 = Abar[1];
  scale = Abar[2];
  Product2_idx_1 = Abar[3];
  for (i = 0; i < 2; i++) {
    rtb_Product_n_tmp = i << 1;
    error_idx_0 = rtb_Z[rtb_Product_n_tmp];
    Product2_idx_0 = Product3_idx_0 * error_idx_0 + Abar_0[rtb_Product_n_tmp];
    t = Abar_0[rtb_Product_n_tmp + 1] + Product3_idx_1 * error_idx_0;
    error_idx_0 = rtb_Z[rtb_Product_n_tmp + 1];
    Abar_0[rtb_Product_n_tmp] = scale * error_idx_0 + Product2_idx_0;
    Abar_0[rtb_Product_n_tmp + 1] = Product2_idx_1 * error_idx_0 + t;
  }

  for (i = 0; i < 2; i++) {
    Product3_idx_0 = Abar_0[i + 2];
    Product3_idx_1 = Abar_0[i];
    Abar_1[i] = (Product3_idx_0 * Abar[2] + Product3_idx_1 * Abar[0]) +
      rtb_Product_b[i];
    Abar_1[i + 2] = (Product3_idx_0 * Abar[3] + Product3_idx_1 * Abar[1]) +
      rtb_Product_b[i + 2];
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    for (rtb_Product_n_tmp = 0; rtb_Product_n_tmp < 4; rtb_Product_n_tmp++) {
      rtb_Add_lx_tmp = rtb_Product_n_tmp << 1;
      error_idx_0 = rtb_Product2[rtb_Add_lx_tmp + i];
      Product3_idx_0 += NRinv[rtb_Add_lx_tmp] * error_idx_0;
      Product3_idx_1 += NRinv[rtb_Add_lx_tmp + 1] * error_idx_0;
    }

    rtb_Product_n_tmp = i << 1;
    rtb_M_0[rtb_Product_n_tmp + 1] = Product3_idx_1;
    rtb_M_0[rtb_Product_n_tmp] = Product3_idx_0;
  }

  mydrone_hal_simulink_DW.MemoryP_DSTATE[0] = Abar_1[0] - rtb_M_0[0];
  mydrone_hal_simulink_DW.MemoryP_DSTATE[1] = Abar_1[1] - rtb_M_0[1];
  mydrone_hal_simulink_DW.MemoryP_DSTATE[2] = Abar_1[2] - rtb_M_0[2];
  mydrone_hal_simulink_DW.MemoryP_DSTATE[3] = Abar_1[3] - rtb_M_0[3];

  /* End of Outputs for SubSystem: '<S3>/CalculatePL' */

  /* DataTypeConversion: '<S1>/Data Type Conversion' incorporates:
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   */
  rtb_Product_b[0] = mydrone_hal_simulink_U.of1_velx;
  rtb_Product_b[1] = mydrone_hal_simulink_U.of1_vely;
  rtb_Product_b[2] = mydrone_hal_simulink_U.radar_velx;
  rtb_Product_b[3] = mydrone_hal_simulink_U.radar_vely;

  /* Delay: '<S3>/MemoryX' incorporates:
   *  Constant: '<S3>/X0'
   */
  if (mydrone_hal_simulink_DW.icLoad_a) {
    mydrone_hal_simulink_DW.MemoryX_DSTATE[0] = 0.0F;
    mydrone_hal_simulink_DW.MemoryX_DSTATE[1] = 0.0F;
  }

  /* Outputs for Enabled SubSystem: '<S30>/MeasurementUpdate' incorporates:
   *  EnablePort: '<S57>/Enable'
   */
  /* Product: '<S57>/C[k]*xhat[k|k-1]' incorporates:
   *  Constant: '<S3>/C'
   *  Delay: '<S3>/MemoryX'
   */
  Product2_idx_0 = 0.0F;
  t = 0.0F;
  Product3_idx_0 = 0.0F;
  Product3_idx_1 = 0.0F;
  for (i = 0; i < 2; i++) {
    error_idx_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[i];
    rtb_Product_n_tmp = i << 2;
    Product2_idx_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_n_tmp] *
      error_idx_0;
    t += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_n_tmp + 1] *
      error_idx_0;
    Product3_idx_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_n_tmp + 2]
      * error_idx_0;
    Product3_idx_1 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_n_tmp + 3]
      * error_idx_0;
  }

  /* End of Product: '<S57>/C[k]*xhat[k|k-1]' */

  /* Sum: '<S57>/Sum' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion'
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   *  Sum: '<S57>/Add1'
   */
  Abar[0] = (real32_T)mydrone_hal_simulink_U.of1_velx - Product2_idx_0;
  Abar[1] = (real32_T)mydrone_hal_simulink_U.of1_vely - t;
  Abar[2] = (real32_T)mydrone_hal_simulink_U.radar_velx - Product3_idx_0;
  Abar[3] = (real32_T)mydrone_hal_simulink_U.radar_vely - Product3_idx_1;

  /* Product: '<S57>/Product3' */
  Product3_idx_0 = 0.0F;
  Product3_idx_1 = 0.0F;

  /* End of Outputs for SubSystem: '<S30>/MeasurementUpdate' */

  /* Outputs for Enabled SubSystem: '<S37>/Enabled Subsystem' incorporates:
   *  EnablePort: '<S59>/Enable'
   */
  /* Product: '<S59>/Product2' */
  Product2_idx_0 = 0.0F;
  Product2_idx_1 = 0.0F;

  /* Delay: '<S3>/MemoryX' incorporates:
   *  Constant: '<S3>/C'
   *  Product: '<S59>/Product'
   */
  t = mydrone_hal_simulink_DW.MemoryX_DSTATE[1];
  rtb_Sum_k = mydrone_hal_simulink_DW.MemoryX_DSTATE[0];

  /* Outputs for Enabled SubSystem: '<S30>/MeasurementUpdate' incorporates:
   *  EnablePort: '<S57>/Enable'
   */
  for (i = 0; i < 4; i++) {
    /* Product: '<S57>/Product3' incorporates:
     *  Product: '<S59>/Product2'
     */
    error_idx_0 = Abar[i];
    rtb_Product_n_tmp = i << 1;
    Product3_idx_0 += rtb_Add_a[rtb_Product_n_tmp] * error_idx_0;
    Product3_idx_1 += rtb_Add_a[rtb_Product_n_tmp + 1] * error_idx_0;

    /* Sum: '<S59>/Add1' incorporates:
     *  Constant: '<S3>/C'
     *  Delay: '<S3>/MemoryX'
     *  Product: '<S59>/Product'
     */
    scale = rtb_Product_b[i] - (mydrone_hal_simulink_ConstP.C_Value[i + 4] * t +
      mydrone_hal_simulink_ConstP.C_Value[i] * rtb_Sum_k);

    /* Product: '<S59>/Product2' incorporates:
     *  Product: '<S57>/Product3'
     */
    Product2_idx_0 += rtb_M[rtb_Product_n_tmp] * scale;
    Product2_idx_1 += rtb_M[rtb_Product_n_tmp + 1] * scale;
  }

  /* End of Outputs for SubSystem: '<S30>/MeasurementUpdate' */
  /* End of Outputs for SubSystem: '<S37>/Enabled Subsystem' */

  /* Outport: '<Root>/fused_velx' incorporates:
   *  Delay: '<S3>/MemoryX'
   *  Sum: '<S37>/Add'
   */
  mydrone_hal_simulink_Y.fused_velx = Product2_idx_0 +
    mydrone_hal_simulink_DW.MemoryX_DSTATE[0];

  /* Outport: '<Root>/fused_vely' incorporates:
   *  Delay: '<S3>/MemoryX'
   *  Sum: '<S37>/Add'
   */
  mydrone_hal_simulink_Y.fused_vely = Product2_idx_1 +
    mydrone_hal_simulink_DW.MemoryX_DSTATE[1];

  /* SignalConversion generated from: '<S4>/ SFunction ' incorporates:
   *  Inport: '<Root>/In13'
   *  Inport: '<Root>/In14'
   *  MATLAB Function: '<S1>/MATLAB Function'
   */
  rtb_TmpSignalConversionAtSFunct[0] = mydrone_hal_simulink_U.target_x;
  rtb_TmpSignalConversionAtSFunct[1] = mydrone_hal_simulink_U.target_y;

  /* MATLAB Function: '<S1>/MATLAB Function' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion1'
   *  Inport: '<Root>/In11'
   *  Inport: '<Root>/In13'
   *  Inport: '<Root>/In14'
   *  Inport: '<Root>/In4'
   *  SignalConversion generated from: '<S4>/ SFunction '
   */
  rtb_AND = false;
  rtb_NOT = true;
  i = 0;
  exitg1 = false;
  while ((!exitg1) && (i < 2)) {
    if (!(rtb_TmpSignalConversionAtSFunct[i] ==
          mydrone_hal_simulink_DW.last_target_point[i])) {
      rtb_NOT = false;
      exitg1 = true;
    } else {
      i++;
    }
  }

  if (rtb_NOT) {
    rtb_AND = true;
  }

  if (!rtb_AND) {
    scale = 1.29246971E-26F;
    mydrone_hal_simulink_DW.start_point[0] =
      mydrone_hal_simulink_DW.last_target_point[0];
    Product2_idx_1 = mydrone_hal_simulink_U.target_x -
      mydrone_hal_simulink_DW.last_target_point[0];
    error_idx_0 = Product2_idx_1;
    Product2_idx_0 = fabsf(Product2_idx_1);
    if (Product2_idx_0 > 1.29246971E-26F) {
      rtb_Sum_k = 1.0F;
      scale = Product2_idx_0;
    } else {
      t = Product2_idx_0 / 1.29246971E-26F;
      rtb_Sum_k = t * t;
    }

    mydrone_hal_simulink_DW.start_point[1] =
      mydrone_hal_simulink_DW.last_target_point[1];
    Product2_idx_1 = mydrone_hal_simulink_U.target_y -
      mydrone_hal_simulink_DW.last_target_point[1];
    Product2_idx_0 = fabsf(Product2_idx_1);
    if (Product2_idx_0 > scale) {
      t = scale / Product2_idx_0;
      rtb_Sum_k = rtb_Sum_k * t * t + 1.0F;
      scale = Product2_idx_0;
    } else {
      t = Product2_idx_0 / scale;
      rtb_Sum_k += t * t;
    }

    rtb_Sum_k = scale * sqrtf(rtb_Sum_k);
    if (rtb_Sum_k > 2.22044605E-16F) {
      mydrone_hal_simulink_DW.theta_1_c = rt_atan2f_snf(Product2_idx_1,
        error_idx_0);
      mydrone_hal_simulink_DW.modulus = error_idx_0 * error_idx_0 +
        Product2_idx_1 * Product2_idx_1;
      mydrone_hal_simulink_DW.modulus = sqrtf(mydrone_hal_simulink_DW.modulus);
    }

    mydrone_hal_simulink_DW.last_target_point[0] =
      mydrone_hal_simulink_U.target_x;
    mydrone_hal_simulink_DW.last_target_point[1] =
      mydrone_hal_simulink_U.target_y;
  }

  error_idx_0 = (real32_T)mydrone_hal_simulink_U.radar_posx -
    mydrone_hal_simulink_DW.start_point[0];
  scale = (real32_T)mydrone_hal_simulink_U.radar_posy -
    mydrone_hal_simulink_DW.start_point[1];
  Product2_idx_1 = sqrtf(error_idx_0 * error_idx_0 + scale * scale);
  if (Product2_idx_1 < 2.22044605E-16F) {
    scale = 0.0F;
    Product2_idx_1 = 0.0F;
  } else {
    error_idx_0 = mydrone_hal_simulink_DW.theta_1_c - rt_atan2f_snf(scale,
      error_idx_0);
    scale = Product2_idx_1 * cosf(error_idx_0);
    Product2_idx_1 *= sinf(error_idx_0);
  }

  theta_1 = mydrone_hal_simulink_DW.theta_1_c;

  /* Sum: '<S64>/Add' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Constant: '<S1>/Constant8'
   *  Product: '<S64>/Product'
   *  Sum: '<S8>/Sum'
   *  Sum: '<S8>/Sum1'
   *  UnitDelay: '<S64>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  mydrone_hal_simulink_DW.UnitDelay_DSTATE_j += (0.0F - Product2_idx_1) * 0.01F
    + (mydrone_hal_simulink_DW.UnitDelay_DSTATE -
       mydrone_hal_simulink_DW.UnitDelay1_DSTATE);

  /* Saturate: '<S64>/Saturation' */
  if (mydrone_hal_simulink_DW.UnitDelay_DSTATE_j > 10.0F) {
    /* Sum: '<S64>/Add' */
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_j = 10.0F;
  } else if (mydrone_hal_simulink_DW.UnitDelay_DSTATE_j < -10.0F) {
    /* Sum: '<S64>/Add' */
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_j = -10.0F;
  }

  /* End of Saturate: '<S64>/Saturation' */

  /* Product: '<S63>/Divide' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Memory: '<S63>/Memory'
   *  Sum: '<S63>/Subtract'
   */
  Product2_idx_0 = (Product2_idx_1 -
                    mydrone_hal_simulink_DW.Memory_PreviousInput) *
    mydrone_hal_simulink_ConstB.Gain_l / 0.01F;

  /* Saturate: '<S63>/Saturation' */
  if (Product2_idx_0 > 10.0F) {
    Product2_idx_0 = 10.0F;
  } else if (Product2_idx_0 < -10.0F) {
    Product2_idx_0 = -10.0F;
  }

  /* Sum: '<S8>/Add' incorporates:
   *  Constant: '<S1>/Constant8'
   *  Saturate: '<S63>/Saturation'
   *  Sum: '<S8>/Sum1'
   *  UnitDelay: '<S64>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  mydrone_hal_simulink_DW.UnitDelay1_DSTATE = ((0.0F - Product2_idx_1) +
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_j) + Product2_idx_0;

  /* Saturate: '<S8>/Saturation' incorporates:
   *  UnitDelay: '<S8>/Unit Delay1'
   */
  if (mydrone_hal_simulink_DW.UnitDelay1_DSTATE > 10.0F) {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE = 10.0F;
  } else if (mydrone_hal_simulink_DW.UnitDelay1_DSTATE < -10.0F) {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE = -10.0F;
  } else {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE =
      mydrone_hal_simulink_DW.UnitDelay1_DSTATE;
  }

  /* End of Saturate: '<S8>/Saturation' */

  /* Sum: '<S7>/Sum1' incorporates:
   *  MATLAB Function: '<S1>/MATLAB Function'
   */
  error_idx_0 = mydrone_hal_simulink_DW.modulus - scale;

  /* Sum: '<S61>/Add' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Product: '<S61>/Product'
   *  Sum: '<S7>/Sum'
   *  UnitDelay: '<S61>/Unit Delay'
   *  UnitDelay: '<S7>/Unit Delay'
   *  UnitDelay: '<S7>/Unit Delay1'
   */
  mydrone_hal_simulink_DW.UnitDelay_DSTATE_fk += error_idx_0 * 0.01F +
    (mydrone_hal_simulink_DW.UnitDelay_DSTATE_f -
     mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a);

  /* Saturate: '<S61>/Saturation' */
  if (mydrone_hal_simulink_DW.UnitDelay_DSTATE_fk > 10.0F) {
    /* Sum: '<S61>/Add' */
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_fk = 10.0F;
  } else if (mydrone_hal_simulink_DW.UnitDelay_DSTATE_fk < -10.0F) {
    /* Sum: '<S61>/Add' */
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_fk = -10.0F;
  }

  /* End of Saturate: '<S61>/Saturation' */

  /* Product: '<S60>/Divide' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Memory: '<S60>/Memory'
   *  Sum: '<S60>/Subtract'
   */
  Product2_idx_0 = (scale - mydrone_hal_simulink_DW.Memory_PreviousInput_e) *
    mydrone_hal_simulink_ConstB.Gain / 0.01F;

  /* Saturate: '<S60>/Saturation' */
  if (Product2_idx_0 > 10.0F) {
    Product2_idx_0 = 10.0F;
  } else if (Product2_idx_0 < -10.0F) {
    Product2_idx_0 = -10.0F;
  }

  /* Sum: '<S7>/Add' incorporates:
   *  Product: '<S62>/Product'
   *  Saturate: '<S60>/Saturation'
   *  UnitDelay: '<S61>/Unit Delay'
   *  UnitDelay: '<S7>/Unit Delay1'
   */
  mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a = (error_idx_0 +
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_fk) + Product2_idx_0;

  /* Saturate: '<S7>/Saturation' incorporates:
   *  UnitDelay: '<S7>/Unit Delay1'
   */
  if (mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a > 10.0F) {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_f = 10.0F;
  } else if (mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a < -10.0F) {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_f = -10.0F;
  } else {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_f =
      mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a;
  }

  /* End of Saturate: '<S7>/Saturation' */

  /* SignalConversion: '<S1>/Signal Conversion' incorporates:
   *  UnitDelay: '<S7>/Unit Delay'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  vel[0] = mydrone_hal_simulink_DW.UnitDelay_DSTATE;
  vel[1] = mydrone_hal_simulink_DW.UnitDelay_DSTATE_f;

  /* MATLAB Function: '<S1>/MATLAB Function1' */
  Product2_idx_0 = sinf(1.57079637F - theta_1);
  t = cosf(1.57079637F - theta_1);

  /* Sum: '<S9>/Sum1' incorporates:
   *  Inport: '<Root>/In10'
   *  Inport: '<Root>/In15'
   */
  error_idx_0 = mydrone_hal_simulink_U.target_z - (real32_T)
    mydrone_hal_simulink_U.radar_posz;

  /* Sum: '<S9>/Sum' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  rtb_Sum_k = mydrone_hal_simulink_Y.world_vel_z -
    mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a4;

  /* UnitDelay: '<S67>/Unit Delay' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  mydrone_hal_simulink_Y.world_vel_z =
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_n;

  /* Sum: '<S67>/Add' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Product: '<S67>/Product'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  mydrone_hal_simulink_Y.world_vel_z += error_idx_0 * 0.01F + rtb_Sum_k;

  /* Saturate: '<S67>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  if (mydrone_hal_simulink_Y.world_vel_z > 10.0F) {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_n = 10.0F;
  } else if (mydrone_hal_simulink_Y.world_vel_z < -10.0F) {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_n = -10.0F;
  } else {
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_n =
      mydrone_hal_simulink_Y.world_vel_z;
  }

  /* End of Saturate: '<S67>/Saturation' */

  /* Product: '<S66>/Divide' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Inport: '<Root>/In10'
   *  Memory: '<S66>/Memory'
   *  Sum: '<S66>/Subtract'
   *  UnitDelay: '<S9>/Unit Delay'
   */
  mydrone_hal_simulink_Y.world_vel_z = (real32_T)(int16_T)
    (mydrone_hal_simulink_U.radar_posz -
     mydrone_hal_simulink_DW.Memory_PreviousInput_a) *
    mydrone_hal_simulink_ConstB.Gain_f / 0.01F;

  /* Saturate: '<S66>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay'
   */
  if (mydrone_hal_simulink_Y.world_vel_z > 10.0F) {
    mydrone_hal_simulink_Y.world_vel_z = 10.0F;
  } else if (mydrone_hal_simulink_Y.world_vel_z < -10.0F) {
    mydrone_hal_simulink_Y.world_vel_z = -10.0F;
  }

  /* End of Saturate: '<S66>/Saturation' */

  /* Sum: '<S9>/Add' incorporates:
   *  Product: '<S68>/Product'
   *  UnitDelay: '<S67>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay'
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a4 = (error_idx_0 +
    mydrone_hal_simulink_DW.UnitDelay_DSTATE_n) +
    mydrone_hal_simulink_Y.world_vel_z;

  /* Saturate: '<S9>/Saturation' incorporates:
   *  UnitDelay: '<S9>/Unit Delay1'
   */
  if (mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a4 > 3.0F) {
    mydrone_hal_simulink_Y.world_vel_z = 3.0F;
  } else if (mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a4 < -3.0F) {
    mydrone_hal_simulink_Y.world_vel_z = -3.0F;
  } else {
    mydrone_hal_simulink_Y.world_vel_z =
      mydrone_hal_simulink_DW.UnitDelay1_DSTATE_a4;
  }

  /* End of Saturate: '<S9>/Saturation' */

  /* Update for Delay: '<S3>/MemoryP' */
  mydrone_hal_simulink_DW.icLoad = false;

  /* Update for Delay: '<S3>/MemoryX' */
  mydrone_hal_simulink_DW.icLoad_a = false;

  /* MATLAB Function: '<S1>/MATLAB Function1' */
  world_vel[0] = t * vel[0] + Product2_idx_0 * vel[1];
  world_vel[1] = -Product2_idx_0 * vel[0] + t * vel[1];

  /* Product: '<S30>/A[k]*xhat[k|k-1]' incorporates:
   *  Constant: '<S3>/A'
   *  Delay: '<S3>/MemoryX'
   */
  Product2_idx_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[0];
  t = 0.0F * mydrone_hal_simulink_DW.MemoryX_DSTATE[0];
  error_idx_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[1];

  /* Update for Memory: '<S63>/Memory' */
  mydrone_hal_simulink_DW.Memory_PreviousInput = Product2_idx_1;

  /* Update for Memory: '<S60>/Memory' */
  mydrone_hal_simulink_DW.Memory_PreviousInput_e = scale;

  /* Update for Memory: '<S66>/Memory' incorporates:
   *  Inport: '<Root>/In10'
   */
  mydrone_hal_simulink_DW.Memory_PreviousInput_a =
    mydrone_hal_simulink_U.radar_posz;

  /* Update for Delay: '<S3>/MemoryX' incorporates:
   *  Constant: '<S3>/A'
   *  Constant: '<S3>/B'
   *  Product: '<S30>/A[k]*xhat[k|k-1]'
   *  Product: '<S30>/B[k]*u[k]'
   *  Product: '<S57>/Product3'
   *  Sum: '<S30>/Add'
   */
  mydrone_hal_simulink_DW.MemoryX_DSTATE[0] = (0.0F * error_idx_0 +
    Product2_idx_0) + Product3_idx_0;
  mydrone_hal_simulink_DW.MemoryX_DSTATE[1] = (t + error_idx_0) + Product3_idx_1;

  /* MATLAB Function: '<S1>/MATLAB Function2' incorporates:
   *  Inport: '<Root>/In17'
   *  Inport: '<Root>/In18'
   *  Inport: '<Root>/In19'
   *  Inport: '<Root>/In20'
   */
  error_idx_0 = mydrone_hal_simulink_U.qz * mydrone_hal_simulink_U.qz * 2.0F;
  Product3_idx_0 = 2.0F * mydrone_hal_simulink_U.qx * mydrone_hal_simulink_U.qy;
  Product3_idx_1 = 2.0F * mydrone_hal_simulink_U.qw * mydrone_hal_simulink_U.qz;

  /* DataTypeConversion: '<S1>/Data Type Conversion2' incorporates:
   *  Inport: '<Root>/In19'
   *  MATLAB Function: '<S1>/MATLAB Function2'
   */
  scale = floorf(((1.0F - mydrone_hal_simulink_U.qy * mydrone_hal_simulink_U.qy *
                   2.0F) - error_idx_0) * world_vel[0] + (Product3_idx_0 +
    Product3_idx_1) * world_vel[1]);
  if (rtIsNaNF(scale) || rtIsInfF(scale)) {
    scale = 0.0F;
  } else {
    scale = fmodf(scale, 65536.0F);
  }

  /* Outport: '<Root>/body_vel' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion2'
   *  MATLAB Function: '<S1>/MATLAB Function2'
   */
  mydrone_hal_simulink_Y.body_vel[0] = (int16_T)(scale < 0.0F ? (int32_T)
    (int16_T)-(int16_T)(uint16_T)-scale : (int32_T)(int16_T)(uint16_T)scale);

  /* DataTypeConversion: '<S1>/Data Type Conversion2' incorporates:
   *  Inport: '<Root>/In18'
   *  MATLAB Function: '<S1>/MATLAB Function2'
   */
  error_idx_0 = floorf(((1.0F - mydrone_hal_simulink_U.qx *
    mydrone_hal_simulink_U.qx * 2.0F) - error_idx_0) * world_vel[1] +
                       (Product3_idx_0 - Product3_idx_1) * world_vel[0]);
  if (rtIsNaNF(error_idx_0) || rtIsInfF(error_idx_0)) {
    error_idx_0 = 0.0F;
  } else {
    error_idx_0 = fmodf(error_idx_0, 65536.0F);
  }

  /* Outport: '<Root>/body_vel' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion2'
   *  MATLAB Function: '<S1>/MATLAB Function2'
   */
  mydrone_hal_simulink_Y.body_vel[1] = (int16_T)(error_idx_0 < 0.0F ? (int32_T)
    (int16_T)-(int16_T)(uint16_T)-error_idx_0 : (int32_T)(int16_T)(uint16_T)
    error_idx_0);

  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
}

/* Model initialize function */
void mydrone_hal_simulink_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (mydrone_hal_simulink_M)->Timing.TaskCounters.cLimit[0] = 1;
  (mydrone_hal_simulink_M)->Timing.TaskCounters.cLimit[1] = 10;

  /* SystemInitialize for Atomic SubSystem: '<Root>/10ms_task' */
  /* InitializeConditions for Delay: '<S3>/MemoryP' */
  mydrone_hal_simulink_DW.icLoad = true;

  /* InitializeConditions for Delay: '<S3>/MemoryX' */
  mydrone_hal_simulink_DW.icLoad_a = true;

  /* End of SystemInitialize for SubSystem: '<Root>/10ms_task' */
}

/* Model terminate function */
void mydrone_hal_simulink_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
