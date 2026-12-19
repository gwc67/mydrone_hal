/*
 * File: drone_algorithm_data.c
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.72
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Fri Dec 18 20:25:56 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "drone_algorithm.h"

/* Invariant block signals (default storage) */
const ConstB_drone_algorithm_T drone_algorithm_ConstB = {
  /* Start of '<Root>/POS_PID ' */
  {
    { 5U, 5U, 5U }                     /* '<S4>/Switch' */
  }
  /* End of '<Root>/POS_PID ' */
};

/* Constant parameters (default storage) */
const ConstP_drone_algorithm_T drone_algorithm_ConstP = {
  /* Pooled Parameter (Expression: single(err_table))
   * Referenced by:
   *   '<S32>/Constant1'
   *   '<S33>/Constant1'
   *   '<S34>/Constant1'
   */
  { 10.0F, 50.0F, 100.0F, 150.0F },

  /* Computed Parameter: Constant3_Value
   * Referenced by: '<S2>/Constant3'
   */
  { 0.15F, 0.0F, 0.0F, 0.0F, 0.0F, 0.15F, 0.0F, 0.0F, 0.0F, 0.0F, 0.1F, 0.0F,
    0.0F, 0.0F, 0.0F, 0.1F },

  /* Computed Parameter: Constant4_Value
   * Referenced by: '<S2>/Constant4'
   */
  { 0.3F, 0.0F, 0.0F, 0.0F, 0.0F, 0.3F, 0.0F, 0.0F, 0.0F, 0.0F, 0.1F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.1F },

  /* Computed Parameter: Constant5_Value
   * Referenced by: '<S2>/Constant5'
   */
  { 0.1F, 0.0F, 0.0F, 0.0F, 0.0F, 0.1F, 0.0F, 0.0F, 0.0F, 0.0F, 0.3F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.3F },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S42>/A'
   *   '<S42>/G'
   */
  { 1.0F, 0.0F, 0.0F, 1.0F },

  /* Computed Parameter: C_Value
   * Referenced by: '<S42>/C'
   */
  { 1.0F, 0.0F, 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 1.0F },

  /* Computed Parameter: Q_Value
   * Referenced by: '<S42>/Q'
   */
  { 0.1F, 0.0F, 0.0F, 0.1F }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
