/*
 * File: mydrone_hal_simulink.c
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

#include "mydrone_hal_simulink.h"
#include "rtwtypes.h"
#include "pos_pid.h"
#include <string.h>
#include <math.h>

/* Named constants for Chart: '<S1>/vel_sensor_task' */
#define mydro_IN_trust_both_radar_anoof ((uint8_T)4U)
#define mydrone_hal__IN_only_anoof_task ((uint8_T)2U)
#define mydrone_hal__IN_only_radar_task ((uint8_T)3U)
#define mydrone_hal_si_IN_both_no_trust ((uint8_T)1U)

/* Exported block signals */
real32_T vel[2];                       /* '<S57>/Signal Conversion' */
real32_T theta_1;                      /* '<S58>/MATLAB Function' */
real32_T world_vel[2];                 /* '<S57>/MATLAB Function1' */

/* Exported block parameters */
real32_T paralle_integrator_max = 15.0F;/* Variable: paralle_integrator_max
                                         * Referenced by:
                                         *   '<S66>/Saturation'
                                         *   '<S69>/Saturation'
                                         */
uint8_T enable_vel = 0U;               /* Variable: enable_vel
                                        * Referenced by: '<S3>/Constant1'
                                        */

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

/* Forward declaration for local functions */
static void mydrone_hal_simulink_mrdiv_h(real32_T A[8], const real32_T B[16]);

/* Function for MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' */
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
  int32_T rtb_Add_l_tmp;
  int32_T rtb_Product3_tmp;
  int32_T rtb_Product_tmp;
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
  real32_T rtb_Product[4];
  real32_T rtb_Z[4];
  real32_T MemoryP_DSTATE;
  real32_T MemoryX_DSTATE;
  real32_T Product2_idx_0;
  real32_T Product2_idx_1;
  real32_T Product3_idx_0;
  real32_T Product3_idx_1;
  real32_T rtb_Product3_0;
  real32_T rtb_Product_0;
  int8_T b_I[4];
  boolean_T rtb_AND;
  boolean_T rtb_NOT;
  boolean_T tmp;
  boolean_T tmp_0;

  /* Outputs for Atomic SubSystem: '<Root>/Subsystem' */
  /* If: '<S3>/If' incorporates:
   *  Constant: '<S3>/Constant1'
   *  Inport: '<Root>/In10'
   *  Inport: '<Root>/In11'
   *  Inport: '<Root>/In13'
   *  Inport: '<Root>/In14'
   *  Inport: '<Root>/In15'
   *  Inport: '<Root>/In16'
   *  Inport: '<Root>/In17'
   *  Inport: '<Root>/In18'
   *  Inport: '<Root>/In19'
   *  Inport: '<Root>/In20'
   *  Inport: '<Root>/In4'
   *  Merge: '<S3>/Merge'
   */
  if (enable_vel > 0) {
    /* Outputs for IfAction SubSystem: '<S3>/POS_PID ' incorporates:
     *  ActionPort: '<S56>/Action Port'
     */
    pos_pid(mydrone_hal_simulink_U.radar_posz, mydrone_hal_simulink_U.qw,
            mydrone_hal_simulink_U.qx, mydrone_hal_simulink_U.qy,
            mydrone_hal_simulink_U.qz, mydrone_hal_simulink_U.radar_posx,
            mydrone_hal_simulink_U.radar_posy, mydrone_hal_simulink_U.target_z,
            mydrone_hal_simulink_U.target_x, mydrone_hal_simulink_U.target_y,
            mydrone_hal_simulink_U.target_yaw, &mydrone_hal_simulink_B.Merge[0],
            &mydrone_hal_simulink_B.Merge[2], &mydrone_hal_simulink_B.Merge[3],
            &mydrone_hal_simulink_B.center_stable,
            &mydrone_hal_simulink_B.alt_stable,
            &mydrone_hal_simulink_B.yaw_stable, &mydrone_hal_simulink_DW.POS_PID);

    /* End of Outputs for SubSystem: '<S3>/POS_PID ' */
  } else {
    /* Outputs for IfAction SubSystem: '<S3>/Enabled Subsystem' incorporates:
     *  ActionPort: '<S55>/Action Port'
     */
    /* Merge: '<S3>/Merge' incorporates:
     *  Constant: '<S55>/Constant'
     *  SignalConversion generated from: '<S55>/body_vel'
     */
    mydrone_hal_simulink_B.Merge[0] = 0;
    mydrone_hal_simulink_B.Merge[1] = 0;
    mydrone_hal_simulink_B.Merge[2] = 0;
    mydrone_hal_simulink_B.Merge[3] = 0;

    /* End of Outputs for SubSystem: '<S3>/Enabled Subsystem' */
  }

  /* End of If: '<S3>/If' */
  /* End of Outputs for SubSystem: '<Root>/Subsystem' */

  /* Outport: '<Root>/body_vel' incorporates:
   *  Merge: '<S3>/Merge'
   */
  mydrone_hal_simulink_Y.body_vel[0] = mydrone_hal_simulink_B.Merge[0];
  mydrone_hal_simulink_Y.body_vel[1] = mydrone_hal_simulink_B.Merge[1];
  mydrone_hal_simulink_Y.body_vel[2] = mydrone_hal_simulink_B.Merge[2];
  mydrone_hal_simulink_Y.body_vel[3] = mydrone_hal_simulink_B.Merge[3];

  /* Outport: '<Root>/center_stable' */
  mydrone_hal_simulink_Y.center_stable = mydrone_hal_simulink_B.center_stable;

  /* Outport: '<Root>/alt_stable' */
  mydrone_hal_simulink_Y.alt_stable = mydrone_hal_simulink_B.alt_stable;

  /* Outport: '<Root>/yaw_stable' */
  mydrone_hal_simulink_Y.yaw_stable = mydrone_hal_simulink_B.yaw_stable;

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
  if (mydrone_hal_simulink_DW.is_active_c6_mydrone_hal_simuli == 0) {
    mydrone_hal_simulink_DW.is_active_c6_mydrone_hal_simuli = 1U;
    mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
      mydro_IN_trust_both_radar_anoof;
    mydrone_hal_simulink_B.R_state = 1U;
  } else {
    switch (mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink) {
     case mydrone_hal_si_IN_both_no_trust:
      if (rtb_NOT && (!rtb_AND)) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal__IN_only_radar_task;
      } else if (rtb_NOT && rtb_AND) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydro_IN_trust_both_radar_anoof;
        mydrone_hal_simulink_B.R_state = 1U;
      } else if ((!rtb_NOT) && rtb_AND) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal__IN_only_anoof_task;
      } else {
        mydrone_hal_simulink_B.R_state = 1U;
      }
      break;

     case mydrone_hal__IN_only_anoof_task:
      tmp = !rtb_AND;
      if ((!rtb_NOT) && tmp) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal_si_IN_both_no_trust;
      } else if (rtb_NOT && tmp) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal__IN_only_radar_task;
      } else if (rtb_NOT && rtb_AND) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydro_IN_trust_both_radar_anoof;
        mydrone_hal_simulink_B.R_state = 1U;
      } else {
        mydrone_hal_simulink_B.R_state = 2U;
      }
      break;

     case mydrone_hal__IN_only_radar_task:
      tmp = !rtb_NOT;
      if (tmp && (!rtb_AND)) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal_si_IN_both_no_trust;
      } else if (tmp && rtb_AND) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal__IN_only_anoof_task;
      } else if (rtb_NOT && rtb_AND) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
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
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal_si_IN_both_no_trust;
      } else if (rtb_NOT && tmp) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
          mydrone_hal__IN_only_radar_task;
      } else if (tmp_0 && rtb_AND) {
        mydrone_hal_simulink_DW.is_c6_mydrone_hal_simulink =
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

  /* Outputs for Atomic SubSystem: '<S4>/ReducedQRN' */
  /* Math: '<S26>/Transpose2' incorporates:
   *  Constant: '<S4>/H'
   *  Product: '<S26>/Product1'
   */
  for (i = 0; i < 4; i++) {
    rtb_Product_tmp = i << 1;
    rtb_Add_a[rtb_Product_tmp] = 0.0F;
    rtb_Add_a[rtb_Product_tmp + 1] = 0.0F;
  }

  for (i = 0; i < 8; i++) {
    rtb_Product3_0 = rtb_Add_a[i];
    rtb_Product3[i] = rtb_Product3_0;
    NRinv[i] = rtb_Product3_0;
  }

  /* End of Math: '<S26>/Transpose2' */

  /* Sum: '<S26>/Add' incorporates:
   *  Constant: '<S4>/Q'
   *  Product: '<S26>/Product1'
   */
  for (i = 0; i < 2; i++) {
    /* Product: '<S26>/Product1' incorporates:
     *  Constant: '<S4>/Q'
     */
    rtb_Product3_0 = mydrone_hal_simulink_ConstP.Q_Value[i + 2];
    Product3_idx_0 = mydrone_hal_simulink_ConstP.Q_Value[i];
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 4; rtb_Product_tmp++) {
      /* Product: '<S26>/Product1' */
      rtb_Add_l_tmp = rtb_Product_tmp << 1;
      rtb_Add_a[i + rtb_Add_l_tmp] = NRinv[rtb_Add_l_tmp + 1] * rtb_Product3_0 +
        NRinv[rtb_Add_l_tmp] * Product3_idx_0;
    }
  }

  /* End of Sum: '<S26>/Add' */
  /* End of Outputs for SubSystem: '<S4>/ReducedQRN' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 8; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S4>/ReducedQRN' */
    /* Product: '<S26>/Product4' */
    NRinv[i] = rtb_Product3[i];

    /* End of Outputs for SubSystem: '<S4>/ReducedQRN' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S4>/ReducedQRN' */
  for (i = 0; i < 4; i++) {
    /* Product: '<S26>/Product3' incorporates:
     *  Sum: '<S26>/Add'
     *  Sum: '<S26>/Add1'
     */
    rtb_Product3_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    Product3_idx_0 = 0.0F;
    rtb_Product_0 = 0.0F;
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 2; rtb_Product_tmp++) {
      rtb_Product3_0 += rtb_Add_a[(i << 1) + rtb_Product_tmp] * 0.0F;
      Product3_idx_1 = rtb_Product3_0;
      Product3_idx_0 = rtb_Product3_0;
      rtb_Product_0 = rtb_Product3_0;
    }

    rtb_Product_tmp = i << 2;
    rtb_Product3[rtb_Product_tmp + 3] = rtb_Product_0;
    rtb_Product3[rtb_Product_tmp + 2] = Product3_idx_0;
    rtb_Product3[rtb_Product_tmp + 1] = Product3_idx_1;
    rtb_Product3[rtb_Product_tmp] = rtb_Product3_0;

    /* End of Product: '<S26>/Product3' */

    /* Product: '<S26>/Product4' incorporates:
     *  Product: '<S26>/Product2'
     */
    rtb_Product3_tmp = i << 1;
    rtb_Product3_0 = NRinv[rtb_Product3_tmp + 1];
    Product3_idx_0 = NRinv[rtb_Product3_tmp];
    for (rtb_Add_l_tmp = 0; rtb_Add_l_tmp < 4; rtb_Add_l_tmp++) {
      /* Outputs for Atomic SubSystem: '<S4>/ScalarExpansionR' */
      /* Sum: '<S26>/Add1' incorporates:
       *  MATLAB Function: '<S31>/ScalarExpansion'
       *  MultiPortSwitch: '<S1>/Multiport Switch'
       */
      rtb_Add1_tmp = rtb_Product_tmp + rtb_Add_l_tmp;
      rtb_Add1[rtb_Add1_tmp] = (rtb_MultiportSwitch[(rtb_Add_l_tmp << 2) + i] +
        rtb_MultiportSwitch[rtb_Add1_tmp]) / 2.0F + ((rtb_Product3_0 * 0.0F +
        Product3_idx_0 * 0.0F) + rtb_Product3[rtb_Add1_tmp]);

      /* End of Outputs for SubSystem: '<S4>/ScalarExpansionR' */
    }

    /* Product: '<S26>/Product2' incorporates:
     *  Constant: '<S4>/G'
     *  Product: '<S26>/Product4'
     *  Sum: '<S26>/Add'
     */
    rtb_Product3_0 = rtb_Add_a[rtb_Product3_tmp];
    Product3_idx_0 = rtb_Product3_0;
    Product3_idx_1 = 0.0F * rtb_Product3_0;
    rtb_Product3_0 = rtb_Add_a[rtb_Product3_tmp + 1];
    rtb_Product2[rtb_Product3_tmp] = 0.0F * rtb_Product3_0 + Product3_idx_0;
    rtb_Product2[rtb_Product3_tmp + 1] = Product3_idx_1 + rtb_Product3_0;
  }

  /* Product: '<S26>/Product' incorporates:
   *  Constant: '<S4>/G'
   *  Constant: '<S4>/Q'
   *  Math: '<S26>/Transpose1'
   */
  for (i = 0; i < 2; i++) {
    rtb_Product3_0 = mydrone_hal_simulink_ConstP.pooled2[i];
    Product3_idx_1 = 0.1F * rtb_Product3_0;
    Product3_idx_0 = 0.0F * rtb_Product3_0;
    rtb_Product3_0 = mydrone_hal_simulink_ConstP.pooled2[i + 2];
    rtb_Product_0 = 0.0F * rtb_Product3_0 + Product3_idx_1;
    rtb_Product3_0 = 0.1F * rtb_Product3_0 + Product3_idx_0;
    rtb_Product_tmp = i << 1;
    rtb_Product[rtb_Product_tmp] = 0.0F * rtb_Product3_0 + rtb_Product_0;
    rtb_Product[rtb_Product_tmp + 1] = 0.0F * rtb_Product_0 + rtb_Product3_0;
  }

  /* End of Product: '<S26>/Product' */
  /* End of Outputs for SubSystem: '<S4>/ReducedQRN' */

  /* Delay: '<S4>/MemoryP' incorporates:
   *  Constant: '<S4>/P0'
   */
  if (mydrone_hal_simulink_DW.icLoad) {
    mydrone_hal_simulink_DW.MemoryP_DSTATE[0] = 10.0F;
    mydrone_hal_simulink_DW.MemoryP_DSTATE[1] = 0.0F;
    mydrone_hal_simulink_DW.MemoryP_DSTATE[2] = 0.0F;
    mydrone_hal_simulink_DW.MemoryP_DSTATE[3] = 10.0F;
  }

  /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
  /* MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Constant: '<S4>/A'
   *  Constant: '<S4>/C'
   *  Delay: '<S4>/MemoryP'
   *  Sum: '<S26>/Add1'
   */
  for (i = 0; i < 2; i++) {
    rtb_Product3_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    Product3_idx_0 = 0.0F;
    rtb_Product_0 = 0.0F;
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 2; rtb_Product_tmp++) {
      Product2_idx_1 = mydrone_hal_simulink_DW.MemoryP_DSTATE[(i << 1) +
        rtb_Product_tmp];
      rtb_Add_l_tmp = rtb_Product_tmp << 2;
      rtb_Product3_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_l_tmp] *
        Product2_idx_1;
      Product3_idx_1 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_l_tmp + 1] *
        Product2_idx_1;
      Product3_idx_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_l_tmp + 2] *
        Product2_idx_1;
      rtb_Product_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Add_l_tmp + 3] *
        Product2_idx_1;
    }

    rtb_Product_tmp = i << 2;
    rtb_Add_a[rtb_Product_tmp + 3] = rtb_Product_0;
    rtb_Add_a[rtb_Product_tmp + 2] = Product3_idx_0;
    rtb_Add_a[rtb_Product_tmp + 1] = Product3_idx_1;
    rtb_Add_a[rtb_Product_tmp] = rtb_Product3_0;
  }

  for (i = 0; i < 4; i++) {
    rtb_Product3_0 = rtb_Add_a[i + 4];
    Product3_idx_1 = rtb_Add_a[i];
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 4; rtb_Product_tmp++) {
      rtb_Add_l_tmp = (rtb_Product_tmp << 2) + i;
      rtb_MultiportSwitch[rtb_Add_l_tmp] =
        (mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp + 4] *
         rtb_Product3_0 + Product3_idx_1 *
         mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp]) +
        rtb_Add1[rtb_Add_l_tmp];
    }
  }

  for (i = 0; i < 2; i++) {
    rtb_Product_tmp = i << 1;
    rtb_Product3_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_tmp];
    Product3_idx_1 = rtb_Product3_0;
    Product3_idx_0 = 0.0F * rtb_Product3_0;
    rtb_Product3_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_tmp + 1];
    Abar_1[rtb_Product_tmp] = 0.0F * rtb_Product3_0 + Product3_idx_1;
    Abar_1[rtb_Product_tmp + 1] = Product3_idx_0 + rtb_Product3_0;
  }

  /* End of Outputs for SubSystem: '<S4>/CalculatePL' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 2; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
    /* MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' */
    rtb_Product3_0 = Abar_1[i + 2];
    Product3_idx_1 = Abar_1[i];

    /* End of Outputs for SubSystem: '<S4>/CalculatePL' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 4; rtb_Product_tmp++) {
      /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
      /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
      /* MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' incorporates:
       *  Constant: '<S4>/C'
       *  Product: '<S26>/Product2'
       */
      rtb_Add_l_tmp = (rtb_Product_tmp << 1) + i;
      rtb_Add_a[rtb_Add_l_tmp] =
        (mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp + 4] *
         rtb_Product3_0 + Product3_idx_1 *
         mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp]) +
        rtb_Product2[rtb_Add_l_tmp];

      /* End of Outputs for SubSystem: '<S4>/CalculatePL' */
      /* End of Outputs for SubSystem: '<Root>/10ms_task' */
    }
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
  /* MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Constant: '<S4>/C'
   *  Delay: '<S4>/MemoryP'
   *  Sum: '<S26>/Add1'
   */
  mydrone_hal_simulink_mrdiv_h(rtb_Add_a, rtb_MultiportSwitch);
  rtb_Product_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[0];
  Product2_idx_1 = mydrone_hal_simulink_DW.MemoryP_DSTATE[1];
  Product2_idx_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[2];
  MemoryP_DSTATE = mydrone_hal_simulink_DW.MemoryP_DSTATE[3];
  for (i = 0; i < 4; i++) {
    rtb_Product3_0 = mydrone_hal_simulink_ConstP.C_Value[i];
    Product3_idx_0 = rtb_Product_0 * rtb_Product3_0;
    Product3_idx_1 = Product2_idx_1 * rtb_Product3_0;
    rtb_Product3_0 = mydrone_hal_simulink_ConstP.C_Value[i + 4];
    rtb_Add_l_tmp = i << 1;
    rtb_M[rtb_Add_l_tmp] = Product2_idx_0 * rtb_Product3_0 + Product3_idx_0;
    rtb_M[rtb_Add_l_tmp + 1] = MemoryP_DSTATE * rtb_Product3_0 + Product3_idx_1;
  }

  mydrone_hal_simulink_mrdiv_h(rtb_M, rtb_MultiportSwitch);
  b_I[1] = 0;
  b_I[2] = 0;
  b_I[0] = 1;
  b_I[3] = 1;
  for (i = 0; i < 2; i++) {
    Product3_idx_0 = rtb_M[i + 2];
    Product3_idx_1 = rtb_M[i];
    rtb_Product3_0 = rtb_M[i + 4];
    rtb_Product_0 = rtb_M[i + 6];
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 2; rtb_Product_tmp++) {
      rtb_Product3_tmp = rtb_Product_tmp << 2;
      rtb_Add_l_tmp = (rtb_Product_tmp << 1) + i;
      Abar[rtb_Add_l_tmp] = (real32_T)b_I[rtb_Add_l_tmp] -
        (((mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 1] *
           Product3_idx_0 + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp]
           * Product3_idx_1) +
          mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 2] *
          rtb_Product3_0) + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp
         + 3] * rtb_Product_0);
      Abar_0[rtb_Product_tmp + (i << 1)] = 0.0F;
    }
  }

  Product3_idx_0 = Abar[0];
  Product3_idx_1 = Abar[1];
  rtb_Product_0 = Abar[2];
  Product2_idx_1 = Abar[3];
  for (i = 0; i < 2; i++) {
    rtb_Product_tmp = i << 1;
    rtb_Product3_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_tmp];
    Product2_idx_0 = Product3_idx_0 * rtb_Product3_0 + Abar_0[rtb_Product_tmp];
    MemoryP_DSTATE = Abar_0[rtb_Product_tmp + 1] + Product3_idx_1 *
      rtb_Product3_0;
    rtb_Product3_0 = mydrone_hal_simulink_DW.MemoryP_DSTATE[rtb_Product_tmp + 1];
    Abar_0[rtb_Product_tmp] = rtb_Product_0 * rtb_Product3_0 + Product2_idx_0;
    Abar_0[rtb_Product_tmp + 1] = Product2_idx_1 * rtb_Product3_0 +
      MemoryP_DSTATE;
  }

  for (i = 0; i < 4; i++) {
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 4; rtb_Product_tmp++) {
      rtb_Product3_0 = rtb_Add1[(i << 2) + rtb_Product_tmp];
      rtb_Add_l_tmp = rtb_Product_tmp << 1;
      Product3_idx_0 += rtb_M[rtb_Add_l_tmp] * rtb_Product3_0;
      Product3_idx_1 += rtb_M[rtb_Add_l_tmp + 1] * rtb_Product3_0;
    }

    rtb_Add_l_tmp = i << 1;
    NRinv[rtb_Add_l_tmp + 1] = Product3_idx_1;
    NRinv[rtb_Add_l_tmp] = Product3_idx_0;
  }

  for (i = 0; i < 2; i++) {
    rtb_Product3_0 = Abar[i];
    Product3_idx_0 = Abar_0[0] * rtb_Product3_0;
    Product3_idx_1 = Abar_0[1] * rtb_Product3_0;
    rtb_Product3_0 = Abar[i + 2];
    rtb_Product3_tmp = i << 1;
    Abar_1[rtb_Product3_tmp] = Abar_0[2] * rtb_Product3_0 + Product3_idx_0;
    Abar_1[rtb_Product3_tmp + 1] = Abar_0[3] * rtb_Product3_0 + Product3_idx_1;
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 4; rtb_Product_tmp++) {
      rtb_Add_l_tmp = rtb_Product_tmp << 1;
      rtb_Product3_0 = rtb_M[rtb_Add_l_tmp + i];
      Product3_idx_0 += NRinv[rtb_Add_l_tmp] * rtb_Product3_0;
      Product3_idx_1 += NRinv[rtb_Add_l_tmp + 1] * rtb_Product3_0;
    }

    rtb_M_0[rtb_Product3_tmp + 1] = Product3_idx_1;
    rtb_M_0[rtb_Product3_tmp] = Product3_idx_0;
  }

  rtb_Z[0] = Abar_1[0] + rtb_M_0[0];
  rtb_Z[1] = Abar_1[1] + rtb_M_0[1];
  rtb_Z[2] = Abar_1[2] + rtb_M_0[2];
  rtb_Z[3] = Abar_1[3] + rtb_M_0[3];

  /* End of Outputs for SubSystem: '<S4>/CalculatePL' */
  /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  for (i = 0; i < 8; i++) {
    /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
    /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
    /* MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' incorporates:
     *  Product: '<S26>/Product2'
     */
    NRinv[i] = rtb_Product2[i];

    /* End of Outputs for SubSystem: '<S4>/CalculatePL' */
    /* End of Outputs for SubSystem: '<Root>/10ms_task' */
  }

  /* Outputs for Atomic SubSystem: '<Root>/10ms_task' */
  /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
  /* MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ' incorporates:
   *  Constant: '<S4>/A'
   *  Constant: '<S4>/C'
   *  Product: '<S26>/Product'
   *  Product: '<S26>/Product2'
   *  Sum: '<S26>/Add1'
   */
  mydrone_hal_simulink_mrdiv_h(NRinv, rtb_Add1);
  for (i = 0; i < 2; i++) {
    Product3_idx_0 = NRinv[i + 2];
    Product3_idx_1 = NRinv[i];
    rtb_Product3_0 = NRinv[i + 4];
    rtb_Product_0 = NRinv[i + 6];
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 2; rtb_Product_tmp++) {
      rtb_Product3_tmp = rtb_Product_tmp << 2;
      rtb_Add_l_tmp = (rtb_Product_tmp << 1) + i;
      Abar[rtb_Add_l_tmp] = mydrone_hal_simulink_ConstP.pooled2[rtb_Add_l_tmp] -
        (((mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 1] *
           Product3_idx_0 + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp]
           * Product3_idx_1) +
          mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp + 2] *
          rtb_Product3_0) + mydrone_hal_simulink_ConstP.C_Value[rtb_Product3_tmp
         + 3] * rtb_Product_0);
      Abar_0[rtb_Product_tmp + (i << 1)] = 0.0F;
    }
  }

  Product3_idx_0 = Abar[0];
  Product3_idx_1 = Abar[1];
  rtb_Product_0 = Abar[2];
  Product2_idx_1 = Abar[3];
  for (i = 0; i < 2; i++) {
    rtb_Product_tmp = i << 1;
    rtb_Product3_0 = rtb_Z[rtb_Product_tmp];
    Product2_idx_0 = Product3_idx_0 * rtb_Product3_0 + Abar_0[rtb_Product_tmp];
    MemoryP_DSTATE = Abar_0[rtb_Product_tmp + 1] + Product3_idx_1 *
      rtb_Product3_0;
    rtb_Product3_0 = rtb_Z[rtb_Product_tmp + 1];
    Abar_0[rtb_Product_tmp] = rtb_Product_0 * rtb_Product3_0 + Product2_idx_0;
    Abar_0[rtb_Product_tmp + 1] = Product2_idx_1 * rtb_Product3_0 +
      MemoryP_DSTATE;
  }

  for (i = 0; i < 2; i++) {
    Product3_idx_0 = Abar_0[i + 2];
    Product3_idx_1 = Abar_0[i];
    Abar_1[i] = (Product3_idx_0 * Abar[2] + Product3_idx_1 * Abar[0]) +
      rtb_Product[i];
    Abar_1[i + 2] = (Product3_idx_0 * Abar[3] + Product3_idx_1 * Abar[1]) +
      rtb_Product[i + 2];
    Product3_idx_0 = 0.0F;
    Product3_idx_1 = 0.0F;
    for (rtb_Product_tmp = 0; rtb_Product_tmp < 4; rtb_Product_tmp++) {
      rtb_Add_l_tmp = rtb_Product_tmp << 1;
      rtb_Product3_0 = rtb_Product2[rtb_Add_l_tmp + i];
      Product3_idx_0 += NRinv[rtb_Add_l_tmp] * rtb_Product3_0;
      Product3_idx_1 += NRinv[rtb_Add_l_tmp + 1] * rtb_Product3_0;
    }

    rtb_Product_tmp = i << 1;
    rtb_M_0[rtb_Product_tmp + 1] = Product3_idx_1;
    rtb_M_0[rtb_Product_tmp] = Product3_idx_0;
  }

  /* End of Outputs for SubSystem: '<S4>/CalculatePL' */

  /* DataTypeConversion: '<S1>/Data Type Conversion' incorporates:
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   */
  rtb_Product[0] = mydrone_hal_simulink_U.of1_velx;
  rtb_Product[1] = mydrone_hal_simulink_U.of1_vely;
  rtb_Product[2] = mydrone_hal_simulink_U.radar_velx;
  rtb_Product[3] = mydrone_hal_simulink_U.radar_vely;

  /* Delay: '<S4>/MemoryX' incorporates:
   *  Constant: '<S4>/X0'
   */
  if (mydrone_hal_simulink_DW.icLoad_a) {
    mydrone_hal_simulink_DW.MemoryX_DSTATE[0] = 0.0F;
    mydrone_hal_simulink_DW.MemoryX_DSTATE[1] = 0.0F;
  }

  /* Outputs for Enabled SubSystem: '<S25>/MeasurementUpdate' incorporates:
   *  EnablePort: '<S52>/Enable'
   */
  /* Product: '<S52>/C[k]*xhat[k|k-1]' incorporates:
   *  Constant: '<S4>/C'
   *  Delay: '<S4>/MemoryX'
   */
  rtb_Product_0 = 0.0F;
  Product2_idx_1 = 0.0F;
  Product3_idx_0 = 0.0F;
  Product3_idx_1 = 0.0F;
  for (i = 0; i < 2; i++) {
    rtb_Product3_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[i];
    rtb_Product_tmp = i << 2;
    rtb_Product_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp] *
      rtb_Product3_0;
    Product2_idx_1 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp + 1] *
      rtb_Product3_0;
    Product3_idx_0 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp + 2] *
      rtb_Product3_0;
    Product3_idx_1 += mydrone_hal_simulink_ConstP.C_Value[rtb_Product_tmp + 3] *
      rtb_Product3_0;
  }

  /* End of Product: '<S52>/C[k]*xhat[k|k-1]' */

  /* Sum: '<S52>/Sum' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion'
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   *  Sum: '<S52>/Add1'
   */
  Abar[0] = (real32_T)mydrone_hal_simulink_U.of1_velx - rtb_Product_0;
  Abar[1] = (real32_T)mydrone_hal_simulink_U.of1_vely - Product2_idx_1;
  Abar[2] = (real32_T)mydrone_hal_simulink_U.radar_velx - Product3_idx_0;
  Abar[3] = (real32_T)mydrone_hal_simulink_U.radar_vely - Product3_idx_1;

  /* Product: '<S52>/Product3' */
  Product3_idx_0 = 0.0F;
  Product3_idx_1 = 0.0F;

  /* End of Outputs for SubSystem: '<S25>/MeasurementUpdate' */

  /* Outputs for Enabled SubSystem: '<S32>/Enabled Subsystem' incorporates:
   *  EnablePort: '<S54>/Enable'
   */
  /* Product: '<S54>/Product2' */
  Product2_idx_0 = 0.0F;
  Product2_idx_1 = 0.0F;

  /* Delay: '<S4>/MemoryX' incorporates:
   *  Constant: '<S4>/C'
   *  Product: '<S54>/Product'
   */
  MemoryP_DSTATE = mydrone_hal_simulink_DW.MemoryX_DSTATE[1];
  MemoryX_DSTATE = mydrone_hal_simulink_DW.MemoryX_DSTATE[0];

  /* Outputs for Enabled SubSystem: '<S25>/MeasurementUpdate' incorporates:
   *  EnablePort: '<S52>/Enable'
   */
  for (i = 0; i < 4; i++) {
    /* Product: '<S52>/Product3' incorporates:
     *  Product: '<S54>/Product2'
     */
    rtb_Product3_0 = Abar[i];
    rtb_Product_tmp = i << 1;
    Product3_idx_0 += rtb_Add_a[rtb_Product_tmp] * rtb_Product3_0;
    Product3_idx_1 += rtb_Add_a[rtb_Product_tmp + 1] * rtb_Product3_0;

    /* Sum: '<S54>/Add1' incorporates:
     *  Constant: '<S4>/C'
     *  Delay: '<S4>/MemoryX'
     *  Product: '<S54>/Product'
     */
    rtb_Product_0 = rtb_Product[i] - (mydrone_hal_simulink_ConstP.C_Value[i + 4]
      * MemoryP_DSTATE + mydrone_hal_simulink_ConstP.C_Value[i] * MemoryX_DSTATE);

    /* Product: '<S54>/Product2' incorporates:
     *  Product: '<S52>/Product3'
     */
    Product2_idx_0 += rtb_M[rtb_Product_tmp] * rtb_Product_0;
    Product2_idx_1 += rtb_M[rtb_Product_tmp + 1] * rtb_Product_0;
  }

  /* End of Outputs for SubSystem: '<S25>/MeasurementUpdate' */
  /* End of Outputs for SubSystem: '<S32>/Enabled Subsystem' */

  /* Outport: '<Root>/fused_velx' incorporates:
   *  Delay: '<S4>/MemoryX'
   *  Sum: '<S32>/Add'
   */
  mydrone_hal_simulink_Y.fused_velx = Product2_idx_0 +
    mydrone_hal_simulink_DW.MemoryX_DSTATE[0];

  /* Outport: '<Root>/fused_vely' incorporates:
   *  Delay: '<S4>/MemoryX'
   *  Sum: '<S32>/Add'
   */
  mydrone_hal_simulink_Y.fused_vely = Product2_idx_1 +
    mydrone_hal_simulink_DW.MemoryX_DSTATE[1];

  /* Update for Delay: '<S4>/MemoryP' incorporates:
   *  MATLAB Function: '<S6>/Discrete-Time KF - Calculate PLMZ'
   */
  mydrone_hal_simulink_DW.icLoad = false;

  /* Outputs for Atomic SubSystem: '<S4>/CalculatePL' */
  mydrone_hal_simulink_DW.MemoryP_DSTATE[0] = Abar_1[0] - rtb_M_0[0];
  mydrone_hal_simulink_DW.MemoryP_DSTATE[1] = Abar_1[1] - rtb_M_0[1];
  mydrone_hal_simulink_DW.MemoryP_DSTATE[2] = Abar_1[2] - rtb_M_0[2];
  mydrone_hal_simulink_DW.MemoryP_DSTATE[3] = Abar_1[3] - rtb_M_0[3];

  /* End of Outputs for SubSystem: '<S4>/CalculatePL' */

  /* Update for Delay: '<S4>/MemoryX' */
  mydrone_hal_simulink_DW.icLoad_a = false;

  /* Product: '<S25>/A[k]*xhat[k|k-1]' incorporates:
   *  Constant: '<S4>/A'
   *  Delay: '<S4>/MemoryX'
   */
  rtb_Product_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[0];
  Product2_idx_1 = 0.0F * mydrone_hal_simulink_DW.MemoryX_DSTATE[0];
  rtb_Product3_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[1];

  /* Update for Delay: '<S4>/MemoryX' incorporates:
   *  Constant: '<S4>/A'
   *  Constant: '<S4>/B'
   *  Product: '<S25>/A[k]*xhat[k|k-1]'
   *  Product: '<S25>/B[k]*u[k]'
   *  Product: '<S52>/Product3'
   *  Sum: '<S25>/Add'
   */
  mydrone_hal_simulink_DW.MemoryX_DSTATE[0] = (0.0F * rtb_Product3_0 +
    rtb_Product_0) + Product3_idx_0;
  mydrone_hal_simulink_DW.MemoryX_DSTATE[1] = (Product2_idx_1 + rtb_Product3_0)
    + Product3_idx_1;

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
  /* InitializeConditions for Delay: '<S4>/MemoryP' */
  mydrone_hal_simulink_DW.icLoad = true;

  /* InitializeConditions for Delay: '<S4>/MemoryX' */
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
