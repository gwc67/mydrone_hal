/*
 * File: drone_algorithm_data.c
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.82
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Sat Dec 19 20:24:06 2026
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
  { 10.0F, 50.0F, 100.0F, 150.0F }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
