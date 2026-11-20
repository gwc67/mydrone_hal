/*
 * File: mydrone_hal_simulink.c
 *
 * Code generated for Simulink model 'mydrone_hal_simulink'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Fri Nov 20 13:18:45 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "mydrone_hal_simulink.h"
#include "rtwtypes.h"

/* Named constants for Chart: '<Root>/vel_sensor_task' */
#define mydrone_hal_si_IN_dispatch_task ((uint8_T)1U)
#define mydrone_hal_simu_IN_fusion_task ((uint8_T)2U)

/* Invariant block signals (default storage) */
const ConstB_mydrone_hal_simulink_T mydrone_hal_simulink_ConstB = {
  { 1.0, 1.0, 1.0, 1.0 }               /* '<S3>/Reshapey' */
};

/* Constant parameters (default storage) */
const ConstP_mydrone_hal_simulink_T mydrone_hal_simulink_ConstP = {
  /* Expression: pInitialization.C
   * Referenced by: '<S3>/C'
   */
  { 1.0, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0, 1.0 },

  /* Expression: pInitialization.L
   * Referenced by: '<S4>/KalmanGainL'
   */
  { 0.10816659994661323, -0.0, 0.0, 0.10816659994661323, 0.54083299973306631,
    0.0, -0.0, 0.54083299973306631 },

  /* Expression: pInitialization.M
   * Referenced by: '<S4>/KalmanGainM'
   */
  { 0.10816659994661326, 0.0, 0.0, 0.10816659994661326, 0.54083299973306631, 0.0,
    0.0, 0.54083299973306631 }
};

/* Block states (default storage) */
DW_mydrone_hal_simulink_T mydrone_hal_simulink_DW;

/* External outputs (root outports fed by signals with default storage) */
ExtY_mydrone_hal_simulink_T mydrone_hal_simulink_Y;

/* Real-time model */
static RT_MODEL_mydrone_hal_simulink_T mydrone_hal_simulink_M_;
RT_MODEL_mydrone_hal_simulink_T *const mydrone_hal_simulink_M =
  &mydrone_hal_simulink_M_;
static void rate_scheduler(void);

/*
 *         This function updates active task flag for each subrate.
 *         The function is called at model base rate, hence the
 *         generated code self-manages all its subrates.
 */
static void rate_scheduler(void)
{
  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (mydrone_hal_simulink_M->Timing.TaskCounters.TID[1])++;
  if ((mydrone_hal_simulink_M->Timing.TaskCounters.TID[1]) > 9) {/* Sample time: [0.01s, 0.0s] */
    mydrone_hal_simulink_M->Timing.TaskCounters.TID[1] = 0;
  }
}

/* Model step function */
void mydrone_hal_simulink_step(void)
{
  real_T tmp[4];
  real_T MemoryX_DSTATE;
  real_T MemoryX_DSTATE_0;
  real_T Product2_idx_0;
  real_T Product2_idx_1;
  real_T Product3_idx_0;
  real_T Product3_idx_1;
  real_T tmp_0;
  int32_T i;
  int32_T tmp_1;
  if (mydrone_hal_simulink_M->Timing.TaskCounters.TID[1] == 0) {
    /* Outputs for Atomic SubSystem: '<Root>/Function-Call Subsystem' */
    /* Delay: '<S3>/MemoryX' incorporates:
     *  Constant: '<S3>/X0'
     */
    if (mydrone_hal_simulink_DW.icLoad) {
      mydrone_hal_simulink_DW.MemoryX_DSTATE[0] = 0.0;
      mydrone_hal_simulink_DW.MemoryX_DSTATE[1] = 0.0;
    }

    /* Outputs for Enabled SubSystem: '<S24>/MeasurementUpdate' incorporates:
     *  EnablePort: '<S55>/Enable'
     */
    /* Product: '<S55>/C[k]*xhat[k|k-1]' incorporates:
     *  Constant: '<S3>/C'
     *  Delay: '<S3>/MemoryX'
     */
    Product2_idx_1 = 0.0;
    Product2_idx_0 = 0.0;
    Product3_idx_0 = 0.0;
    Product3_idx_1 = 0.0;
    for (i = 0; i < 2; i++) {
      tmp_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[i];
      tmp_1 = i << 2;
      Product2_idx_1 += mydrone_hal_simulink_ConstP.C_Value[tmp_1] * tmp_0;
      Product2_idx_0 += mydrone_hal_simulink_ConstP.C_Value[tmp_1 + 1] * tmp_0;
      Product3_idx_0 += mydrone_hal_simulink_ConstP.C_Value[tmp_1 + 2] * tmp_0;
      Product3_idx_1 += mydrone_hal_simulink_ConstP.C_Value[tmp_1 + 3] * tmp_0;
    }

    /* End of Product: '<S55>/C[k]*xhat[k|k-1]' */

    /* Sum: '<S55>/Sum' incorporates:
     *  Sum: '<S55>/Add1'
     */
    tmp[0] = mydrone_hal_simulink_ConstB.Reshapey[0] - Product2_idx_1;
    tmp[1] = mydrone_hal_simulink_ConstB.Reshapey[1] - Product2_idx_0;
    tmp[2] = mydrone_hal_simulink_ConstB.Reshapey[2] - Product3_idx_0;
    tmp[3] = mydrone_hal_simulink_ConstB.Reshapey[3] - Product3_idx_1;

    /* Product: '<S55>/Product3' */
    Product3_idx_0 = 0.0;
    Product3_idx_1 = 0.0;

    /* End of Outputs for SubSystem: '<S24>/MeasurementUpdate' */

    /* Outputs for Enabled SubSystem: '<S31>/Enabled Subsystem' incorporates:
     *  EnablePort: '<S57>/Enable'
     */
    /* Product: '<S57>/Product2' */
    Product2_idx_0 = 0.0;
    Product2_idx_1 = 0.0;

    /* Delay: '<S3>/MemoryX' incorporates:
     *  Constant: '<S3>/C'
     *  Product: '<S57>/Product'
     */
    MemoryX_DSTATE = mydrone_hal_simulink_DW.MemoryX_DSTATE[1];
    MemoryX_DSTATE_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[0];

    /* Outputs for Enabled SubSystem: '<S24>/MeasurementUpdate' incorporates:
     *  EnablePort: '<S55>/Enable'
     */
    for (i = 0; i < 4; i++) {
      /* Product: '<S55>/Product3' incorporates:
       *  Constant: '<S4>/KalmanGainL'
       *  Constant: '<S4>/KalmanGainM'
       *  Product: '<S57>/Product2'
       */
      tmp_0 = tmp[i];
      tmp_1 = i << 1;
      Product3_idx_0 += mydrone_hal_simulink_ConstP.KalmanGainL_Value[tmp_1] *
        tmp_0;
      Product3_idx_1 += mydrone_hal_simulink_ConstP.KalmanGainL_Value[tmp_1 + 1]
        * tmp_0;

      /* Sum: '<S57>/Add1' incorporates:
       *  Constant: '<S3>/C'
       *  Delay: '<S3>/MemoryX'
       *  Product: '<S57>/Product'
       */
      tmp_0 = mydrone_hal_simulink_ConstB.Reshapey[i] -
        (mydrone_hal_simulink_ConstP.C_Value[i + 4] * MemoryX_DSTATE +
         mydrone_hal_simulink_ConstP.C_Value[i] * MemoryX_DSTATE_0);

      /* Product: '<S57>/Product2' incorporates:
       *  Constant: '<S4>/KalmanGainL'
       *  Constant: '<S4>/KalmanGainM'
       *  Product: '<S55>/Product3'
       */
      Product2_idx_0 += mydrone_hal_simulink_ConstP.KalmanGainM_Value[tmp_1] *
        tmp_0;
      Product2_idx_1 += mydrone_hal_simulink_ConstP.KalmanGainM_Value[tmp_1 + 1]
        * tmp_0;
    }

    /* End of Outputs for SubSystem: '<S24>/MeasurementUpdate' */
    /* End of Outputs for SubSystem: '<S31>/Enabled Subsystem' */

    /* Update for Delay: '<S3>/MemoryX' */
    mydrone_hal_simulink_DW.icLoad = false;

    /* Outport: '<Root>/Out1' incorporates:
     *  Delay: '<S3>/MemoryX'
     *  Sum: '<S31>/Add'
     */
    mydrone_hal_simulink_Y.Out1 = Product2_idx_0 +
      mydrone_hal_simulink_DW.MemoryX_DSTATE[0];

    /* Outport: '<Root>/fused_vely' incorporates:
     *  Delay: '<S3>/MemoryX'
     *  Sum: '<S31>/Add'
     */
    mydrone_hal_simulink_Y.fused_vely = Product2_idx_1 +
      mydrone_hal_simulink_DW.MemoryX_DSTATE[1];

    /* Product: '<S24>/A[k]*xhat[k|k-1]' incorporates:
     *  Constant: '<S3>/A'
     *  Delay: '<S3>/MemoryX'
     */
    Product2_idx_1 = mydrone_hal_simulink_DW.MemoryX_DSTATE[0];
    Product2_idx_0 = 0.0 * mydrone_hal_simulink_DW.MemoryX_DSTATE[0];
    tmp_0 = mydrone_hal_simulink_DW.MemoryX_DSTATE[1];

    /* Update for Delay: '<S3>/MemoryX' incorporates:
     *  Constant: '<S3>/A'
     *  Constant: '<S3>/B'
     *  Product: '<S24>/A[k]*xhat[k|k-1]'
     *  Product: '<S24>/B[k]*u[k]'
     *  Product: '<S55>/Product3'
     *  Sum: '<S24>/Add'
     */
    mydrone_hal_simulink_DW.MemoryX_DSTATE[0] = (0.0 * tmp_0 + Product2_idx_1) +
      Product3_idx_0;
    mydrone_hal_simulink_DW.MemoryX_DSTATE[1] = (Product2_idx_0 + tmp_0) +
      Product3_idx_1;

    /* End of Outputs for SubSystem: '<Root>/Function-Call Subsystem' */

    /* Chart: '<Root>/vel_sensor_task' */
    if (mydrone_hal_simulink_DW.is_active_c3_mydrone_hal_simuli == 0) {
      mydrone_hal_simulink_DW.is_active_c3_mydrone_hal_simuli = 1U;
      mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
        mydrone_hal_si_IN_dispatch_task;
    } else {
      switch (mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink) {
       case mydrone_hal_si_IN_dispatch_task:
        mydrone_hal_simulink_DW.is_c3_mydrone_hal_simulink =
          mydrone_hal_simu_IN_fusion_task;
        break;

       case mydrone_hal_simu_IN_fusion_task:
        break;

       default:
        /* case IN_only_radar_task: */
        break;
      }
    }

    /* End of Chart: '<Root>/vel_sensor_task' */
  }

  rate_scheduler();
}

/* Model initialize function */
void mydrone_hal_simulink_initialize(void)
{
  /* SystemInitialize for Atomic SubSystem: '<Root>/Function-Call Subsystem' */
  /* InitializeConditions for Delay: '<S3>/MemoryX' */
  mydrone_hal_simulink_DW.icLoad = true;

  /* End of SystemInitialize for SubSystem: '<Root>/Function-Call Subsystem' */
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
