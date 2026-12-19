/*
 * File: drone_algorithm_types.h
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

#ifndef drone_algorithm_types_h_
#define drone_algorithm_types_h_
#include "rtwtypes.h"
#ifndef DEFINED_TYPEDEF_FOR_of_sensor_
#define DEFINED_TYPEDEF_FOR_of_sensor_

/* 光流传感器的所有数据 */
typedef struct {
  /* 光流传感器的是否在发送数据（速度，距离） */
  boolean_T of_work_status;

  /* 速度数据的健康状态 */
  boolean_T of1_state;

  /* x速度 */
  int16_T of1_velx;

  /* y速度 */
  int16_T of1_vely;

  /* 高度 */
  uint32_T of_distance;
} of_sensor;

#endif

#ifndef DEFINED_TYPEDEF_FOR_radar_sensor_T_
#define DEFINED_TYPEDEF_FOR_radar_sensor_T_

/* 雷达的各种数据源 */
typedef struct {
  int16_T radar_posx;
  int16_T radar_posy;
  int16_T radar_posz;
  real32_T qw;
  real32_T qx;
  real32_T qy;
  real32_T qz;
} radar_sensor_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_target_point_T_
#define DEFINED_TYPEDEF_FOR_target_point_T_

typedef struct {
  int16_T target_x;
  int16_T target_y;
  int16_T target_z;
  int16_T target_yaw;
} target_point_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_radar_vel_T_
#define DEFINED_TYPEDEF_FOR_radar_vel_T_

typedef struct {
  int16_T radar_vel_x;
  int16_T radar_vel_y;
  int16_T radar_vel_z;
  boolean_T vel_lost;
} radar_vel_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_body_vel_T_
#define DEFINED_TYPEDEF_FOR_body_vel_T_

typedef struct {
  int16_T body_vel_x;
  int16_T body_vel_y;
  int16_T body_vel_z;
  int16_T body_vel_yaw;
} body_vel_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_stable_T_
#define DEFINED_TYPEDEF_FOR_stable_T_

typedef struct {
  boolean_T center_stable;
  boolean_T alt_stable;
  boolean_T yaw_stable;
} stable_T;

#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_drone_algorithm_T RT_MODEL_drone_algorithm_T;

#endif                                 /* drone_algorithm_types_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
