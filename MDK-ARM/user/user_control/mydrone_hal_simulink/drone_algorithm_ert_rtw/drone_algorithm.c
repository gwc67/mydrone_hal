/*
 * File: drone_algorithm.c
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
#include "kf_filiter.h"
#include "pos_pid.h"
#include "drone_algorithm_types.h"
#include "rtwtypes.h"

/* Exported block signals */
real32_T vel[2];                       /* '<S3>/Signal Conversion' */
real32_T theta_1;                      /* '<S4>/MATLAB Function' */
real32_T world_vel[2];                 /* '<S3>/MATLAB Function1' */

/* Exported block parameters */
real32_T pos_pid_ki = 0.15F;           /* Variable: pos_pid_ki
                                        * Referenced by: '<S3>/Constant3'
                                        */
real32_T pos_pid_kp = 0.2F;            /* Variable: pos_pid_kp
                                        * Referenced by: '<S3>/Constant6'
                                        */
real32_T pos_pid_z_ki = 0.15F;         /* Variable: pos_pid_z_ki
                                        * Referenced by: '<S3>/Constant4'
                                        */
real32_T pos_pid_z_kp = 0.2F;          /* Variable: pos_pid_z_kp
                                        * Referenced by: '<S3>/Constant7'
                                        */
real32_T pos_yaw_ki = 0.2F;            /* Variable: pos_yaw_ki
                                        * Referenced by: '<S3>/Constant5'
                                        */
real32_T pos_yaw_kp = 0.2F;            /* Variable: pos_yaw_kp
                                        * Referenced by: '<S3>/Constant1'
                                        */
real32_T vel_intrgral_max = 2.0F;      /* Variable: vel_intrgral_max
                                        * Referenced by:
                                        *   '<S12>/Saturation'
                                        *   '<S15>/Saturation'
                                        *   '<S18>/Saturation'
                                        */

/* Block signals (default storage) */
B_drone_algorithm_T drone_algorithm_B;

/* Block states (default storage) */
DW_drone_algorithm_T drone_algorithm_DW;

/* External inputs (root inport signals with default storage) */
ExtU_drone_algorithm_T drone_algorithm_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_drone_algorithm_T drone_algorithm_Y;

/* Real-time model */
static RT_MODEL_drone_algorithm_T drone_algorithm_M_;
RT_MODEL_drone_algorithm_T *const drone_algorithm_M = &drone_algorithm_M_;

/* Model step function for TID0 */
void drone_algorithm_step0(void)       /* Sample time: [0.001s, 0.0s] */
{
  /* (no output/update code required) */
}

/* Model step function for TID1 */
void drone_algorithm_step1(void)       /* Sample time: [0.01s, 0.0s] */
{
  of_sensor rtb_BusCreator;
  radar_sensor_T rtb_BusCreator1;
  radar_vel_T rtb_BusCreator3;
  target_point_T rtb_BusCreator2;
  int16_T rtb_DataTypeConversion1[2];

  /* BusCreator: '<Root>/Bus Creator' incorporates:
   *  Inport: '<Root>/In12'
   *  Inport: '<Root>/In6'
   *  Inport: '<Root>/In7'
   *  Inport: '<Root>/In8'
   *  Inport: '<Root>/In9'
   */
  rtb_BusCreator.of_work_status = drone_algorithm_U.of_work_status;
  rtb_BusCreator.of1_state = drone_algorithm_U.of1_state;
  rtb_BusCreator.of1_velx = drone_algorithm_U.of1_velx;
  rtb_BusCreator.of1_vely = drone_algorithm_U.of1_vely;
  rtb_BusCreator.of_distance = drone_algorithm_U.of_distance;

  /* BusCreator: '<Root>/Bus Creator3' incorporates:
   *  Inport: '<Root>/In1'
   *  Inport: '<Root>/In17'
   *  Inport: '<Root>/In2'
   *  Inport: '<Root>/In3'
   */
  rtb_BusCreator3.radar_vel_x = drone_algorithm_U.radar_vel_x;
  rtb_BusCreator3.radar_vel_y = drone_algorithm_U.radar_vel_y;
  rtb_BusCreator3.radar_vel_z = drone_algorithm_U.radar_vel_z;
  rtb_BusCreator3.vel_lost = drone_algorithm_U.vel_lost;

  /* Outputs for Atomic SubSystem: '<Root>/kf_filiter' */
  vel_fusion_task(&rtb_BusCreator, &rtb_BusCreator3, rtb_DataTypeConversion1,
                  &drone_algorithm_B.kf_filiter, &drone_algorithm_DW.kf_filiter);

  /* End of Outputs for SubSystem: '<Root>/kf_filiter' */

  /* Outport: '<Root>/fused_velx' */
  drone_algorithm_Y.fused_velx = rtb_DataTypeConversion1[0];

  /* Outport: '<Root>/fused_vely' */
  drone_algorithm_Y.fused_vely = rtb_DataTypeConversion1[1];

  /* BusCreator: '<Root>/Bus Creator1' incorporates:
   *  Inport: '<Root>/In10'
   *  Inport: '<Root>/In11'
   *  Inport: '<Root>/In18'
   *  Inport: '<Root>/In19'
   *  Inport: '<Root>/In20'
   *  Inport: '<Root>/In4'
   *  Inport: '<Root>/In5'
   */
  rtb_BusCreator1.radar_posx = drone_algorithm_U.radar_posx;
  rtb_BusCreator1.radar_posy = drone_algorithm_U.radar_posy;
  rtb_BusCreator1.radar_posz = drone_algorithm_U.radar_posz;
  rtb_BusCreator1.qw = drone_algorithm_U.qw;
  rtb_BusCreator1.qx = drone_algorithm_U.qx;
  rtb_BusCreator1.qy = drone_algorithm_U.qy;
  rtb_BusCreator1.qz = drone_algorithm_U.qz;

  /* BusCreator: '<Root>/Bus Creator2' incorporates:
   *  Inport: '<Root>/In13'
   *  Inport: '<Root>/In14'
   *  Inport: '<Root>/In15'
   *  Inport: '<Root>/In16'
   */
  rtb_BusCreator2.target_x = drone_algorithm_U.target_x;
  rtb_BusCreator2.target_y = drone_algorithm_U.target_y;
  rtb_BusCreator2.target_z = drone_algorithm_U.target_z;
  rtb_BusCreator2.target_yaw = drone_algorithm_U.target_yaw;

  /* Outputs for Atomic SubSystem: '<Root>/POS_PID ' */

  /* Outport: '<Root>/stable' incorporates:
   *  Outport: '<Root>/body_vel'
   */
  pos_pid(&rtb_BusCreator1, &rtb_BusCreator2, &drone_algorithm_Y.body_vel,
          &drone_algorithm_Y.stable, &drone_algorithm_ConstB.POS_PID,
          &drone_algorithm_DW.POS_PID);

  /* End of Outputs for SubSystem: '<Root>/POS_PID ' */
}

/* Model initialize function */
void drone_algorithm_initialize(void)
{
  /* Registration code */

  /* Set task counter limit used by the static main program */
  (drone_algorithm_M)->Timing.TaskCounters.cLimit[0] = 1;
  (drone_algorithm_M)->Timing.TaskCounters.cLimit[1] = 10;

  /* SystemInitialize for Atomic SubSystem: '<Root>/kf_filiter' */
  vel_fusion_task_Init(&drone_algorithm_DW.kf_filiter);

  /* End of SystemInitialize for SubSystem: '<Root>/kf_filiter' */
}

/* Model terminate function */
void drone_algorithm_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
