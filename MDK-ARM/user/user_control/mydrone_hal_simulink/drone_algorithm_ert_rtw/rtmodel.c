/*
 * File: rtmodel.c
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.64
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Thu Dec 17 17:47:30 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "rtmodel.h"

/* Use this function only if you need to maintain compatibility with an existing static main program. */
void drone_algorithm_step(int_T tid)
{
  switch (tid) {
   case 0 :
    drone_algorithm_step0();
    break;

   case 1 :
    drone_algorithm_step1();
    break;

   default :
    /* do nothing */
    break;
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
