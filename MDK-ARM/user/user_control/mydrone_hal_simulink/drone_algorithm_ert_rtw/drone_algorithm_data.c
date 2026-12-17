/*
 * File: drone_algorithm_data.c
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

#include "drone_algorithm.h"

/* Invariant block signals (default storage) */
const ConstB_drone_algorithm_T drone_algorithm_ConstB = {
  /* Start of '<Root>/POS_PID ' */
  {
    -0.0F,                             /* '<S11>/Gain' */
    -0.0F,                             /* '<S14>/Gain' */
    -0.0F,                             /* '<S17>/Gain' */
    -0.0F,                             /* '<S20>/Gain' */

    { 5U, 5U, 5U }                     /* '<S4>/Switch' */
  }
  /* End of '<Root>/POS_PID ' */
};

/* Constant parameters (default storage) */
const ConstP_drone_algorithm_T drone_algorithm_ConstP = {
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
   *   '<S26>/A'
   *   '<S26>/G'
   */
  { 1.0F, 0.0F, 0.0F, 1.0F },

  /* Computed Parameter: C_Value
   * Referenced by: '<S26>/C'
   */
  { 1.0F, 0.0F, 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 1.0F },

  /* Computed Parameter: Q_Value
   * Referenced by: '<S26>/Q'
   */
  { 0.1F, 0.0F, 0.0F, 0.1F }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
