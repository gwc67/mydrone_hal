/*
 * File: drone_algorithm.h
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

#ifndef drone_algorithm_h_
#define drone_algorithm_h_
#ifndef drone_algorithm_COMMON_INCLUDES_
#define drone_algorithm_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* drone_algorithm_COMMON_INCLUDES_ */

#include "drone_algorithm_types.h"
#include "kf_filiter.h"
#include "pos_pid.h"
#include "rtGetNaN.h"
#include <math.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmCounterLimit
#define rtmCounterLimit(rtm, idx)      ((rtm)->Timing.TaskCounters.cLimit[(idx)])
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
#define rtmStepTask(rtm, idx)          ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmTaskCounter
#define rtmTaskCounter(rtm, idx)       ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

/* Exported data define */

/* Definition for custom storage class: Define */
#define vel_intrgral_max               10.0F                     /* Referenced by:
                                                                  * '<S15>/Saturation'
                                                                  * '<S22>/Saturation'
                                                                  * '<S29>/Saturation'
                                                                  */

/* Block signals (default storage) */
typedef struct {
  B_vel_fusion_task_T kf_filiter;      /* '<Root>/kf_filiter' */
} B_drone_algorithm_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  DW_vel_fusion_task_T kf_filiter;     /* '<Root>/kf_filiter' */
  DW_pos_pid_T POS_PID;                /* '<Root>/POS_PID ' */
} DW_drone_algorithm_T;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCE_pos_pid_T POS_PID;               /* '<Root>/POS_PID ' */
} PrevZCX_drone_algorithm_T;

/* Invariant block signals (default storage) */
typedef struct {
  ConstB_pos_pid_T POS_PID;            /* '<Root>/POS_PID ' */
} ConstB_drone_algorithm_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Pooled Parameter (Expression: single(err_table))
   * Referenced by:
   *   '<S32>/Constant1'
   *   '<S33>/Constant1'
   *   '<S34>/Constant1'
   */
  real32_T pooled2[4];

  /* Computed Parameter: Constant3_Value
   * Referenced by: '<S2>/Constant3'
   */
  real32_T Constant3_Value[16];

  /* Computed Parameter: Constant4_Value
   * Referenced by: '<S2>/Constant4'
   */
  real32_T Constant4_Value[16];

  /* Computed Parameter: Constant5_Value
   * Referenced by: '<S2>/Constant5'
   */
  real32_T Constant5_Value[16];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S42>/A'
   *   '<S42>/G'
   */
  real32_T pooled6[4];

  /* Computed Parameter: C_Value
   * Referenced by: '<S42>/C'
   */
  real32_T C_Value[8];

  /* Computed Parameter: Q_Value
   * Referenced by: '<S42>/Q'
   */
  real32_T Q_Value[4];
} ConstP_drone_algorithm_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  boolean_T of_work_status;            /* '<Root>/In6' */
  boolean_T of1_state;                 /* '<Root>/In12' */
  int16_T of1_velx;                    /* '<Root>/In7' */
  int16_T of1_vely;                    /* '<Root>/In8' */
  uint32_T of_distance;                /* '<Root>/In9' */
  int16_T radar_vel_x;                 /* '<Root>/In1' */
  int16_T radar_vel_y;                 /* '<Root>/In2' */
  int16_T radar_vel_z;                 /* '<Root>/In3' */
  int16_T radar_posx;                  /* '<Root>/In4' */
  int16_T radar_posz;                  /* '<Root>/In10' */
  int16_T radar_posy;                  /* '<Root>/In11' */
  real32_T qw;                         /* '<Root>/In5' */
  int16_T target_x;                    /* '<Root>/In13' */
  int16_T target_y;                    /* '<Root>/In14' */
  int16_T target_z;                    /* '<Root>/In15' */
  int16_T target_yaw;                  /* '<Root>/In16' */
  boolean_T vel_lost;                  /* '<Root>/In17' */
  real32_T qx;                         /* '<Root>/In18' */
  real32_T qy;                         /* '<Root>/In19' */
  real32_T qz;                         /* '<Root>/In20' */
  uint8_T reset_signal;                /* '<Root>/reset_signal' */
} ExtU_drone_algorithm_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  int16_T fused_velx;                  /* '<Root>/fused_velx' */
  int16_T fused_vely;                  /* '<Root>/fused_vely' */
  stable_T body_vel;                   /* '<Root>/body_vel' */
  body_vel_T stable;                   /* '<Root>/stable' */
} ExtY_drone_algorithm_T;

/* Real-time Model Data Structure */
struct tag_RTM_drone_algorithm_T {
  const char_T * volatile errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint8_T TID[2];
      uint8_T cLimit[2];
    } TaskCounters;
  } Timing;
};

/* Block signals (default storage) */
extern B_drone_algorithm_T drone_algorithm_B;

/* Block states (default storage) */
extern DW_drone_algorithm_T drone_algorithm_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_drone_algorithm_T drone_algorithm_PrevZCX;

/* External inputs (root inport signals with default storage) */
extern ExtU_drone_algorithm_T drone_algorithm_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_drone_algorithm_T drone_algorithm_Y;
extern const ConstB_drone_algorithm_T drone_algorithm_ConstB;/* constant block i/o */

/* Constant parameters (default storage) */
extern const ConstP_drone_algorithm_T drone_algorithm_ConstP;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T vel[2];                /* '<S3>/Signal Conversion' */
extern real32_T lenght_err;            /* '<S4>/MATLAB Function3' */
extern real32_T theta_1;               /* '<S4>/MATLAB Function' */
extern real32_T world_vel[2];          /* '<S3>/MATLAB Function1' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T pos_pid_ki;            /* Variable: pos_pid_ki
                                        * Referenced by:
                                        *   '<S12>/Constant3'
                                        *   '<S26>/Constant3'
                                        */
extern real32_T pos_pid_kp;            /* Variable: pos_pid_kp
                                        * Referenced by:
                                        *   '<S13>/Constant'
                                        *   '<S27>/Constant'
                                        */
extern real32_T pos_pid_z_ki;          /* Variable: pos_pid_z_ki
                                        * Referenced by: '<S19>/Constant3'
                                        */
extern real32_T pos_pid_z_kp;          /* Variable: pos_pid_z_kp
                                        * Referenced by: '<S20>/Constant'
                                        */
extern real32_T pos_yaw_ki;            /* Variable: pos_yaw_ki
                                        * Referenced by: '<S33>/Constant3'
                                        */
extern real32_T pos_yaw_kp;            /* Variable: pos_yaw_kp
                                        * Referenced by: '<S34>/Constant'
                                        */
extern real32_T vel_intrgral_min;      /* Variable: vel_intrgral_min
                                        * Referenced by:
                                        *   '<S15>/Saturation'
                                        *   '<S22>/Saturation'
                                        *   '<S29>/Saturation'
                                        */
extern real32_T vel_out_max;           /* Variable: vel_out_max
                                        * Referenced by:
                                        *   '<S7>/Saturation'
                                        *   '<S8>/Saturation'
                                        *   '<S9>/Saturation'
                                        *   '<S10>/Saturation'
                                        *   '<S16>/Saturation'
                                        *   '<S23>/Saturation'
                                        *   '<S30>/Saturation'
                                        *   '<S37>/Saturation'
                                        */
extern real32_T vel_out_min;           /* Variable: vel_out_min
                                        * Referenced by:
                                        *   '<S7>/Saturation'
                                        *   '<S8>/Saturation'
                                        *   '<S9>/Saturation'
                                        *   '<S10>/Saturation'
                                        *   '<S16>/Saturation'
                                        *   '<S23>/Saturation'
                                        *   '<S30>/Saturation'
                                        *   '<S37>/Saturation'
                                        */

/* Model entry point functions */
extern void drone_algorithm_initialize(void);
extern void drone_algorithm_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void drone_algorithm_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void drone_algorithm_terminate(void);

/* Exported data declaration */

/* Const memory section */
/* Declaration for custom storage class: Const */
extern const real32_T kd_gain_table[4];/* Referenced by:
                                        * '<S11>/Constant2'
                                        * '<S18>/Constant2'
                                        * '<S25>/Constant2'
                                        * '<S32>/Constant2'
                                        */
extern const real32_T ki_gain_table[4];/* Referenced by:
                                        * '<S12>/Constant2'
                                        * '<S19>/Constant2'
                                        * '<S26>/Constant2'
                                        * '<S33>/Constant2'
                                        */
extern const real32_T kp_gain_table[4];/* Referenced by:
                                        * '<S13>/Constant2'
                                        * '<S20>/Constant2'
                                        * '<S27>/Constant2'
                                        * '<S34>/Constant2'
                                        */
extern const real32_T pos_err_table[4];/* Referenced by:
                                        * '<S11>/Constant1'
                                        * '<S12>/Constant1'
                                        * '<S13>/Constant1'
                                        * '<S18>/Constant1'
                                        * '<S19>/Constant1'
                                        * '<S20>/Constant1'
                                        * '<S25>/Constant1'
                                        * '<S26>/Constant1'
                                        * '<S27>/Constant1'
                                        */

/* Real-time Model object */
extern RT_MODEL_drone_algorithm_T *const drone_algorithm_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S47>/Data Type Duplicate' : Unused code path elimination
 * Block '<S48>/Data Type Duplicate' : Unused code path elimination
 * Block '<S49>/Data Type Duplicate' : Unused code path elimination
 * Block '<S50>/Data Type Duplicate' : Unused code path elimination
 * Block '<S52>/Data Type Duplicate' : Unused code path elimination
 * Block '<S53>/Data Type Duplicate' : Unused code path elimination
 * Block '<S54>/Data Type Duplicate' : Unused code path elimination
 * Block '<S55>/Data Type Duplicate' : Unused code path elimination
 * Block '<S56>/Data Type Duplicate' : Unused code path elimination
 * Block '<S57>/Data Type Duplicate' : Unused code path elimination
 * Block '<S60>/Data Type Duplicate' : Unused code path elimination
 * Block '<S61>/Data Type Duplicate' : Unused code path elimination
 * Block '<S81>/CheckSignalProperties' : Unused code path elimination
 * Block '<S84>/CheckSignalProperties' : Unused code path elimination
 * Block '<S85>/CheckSignalProperties' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope1' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope3' : Unused code path elimination
 * Block '<S15>/Gain' : Eliminated nontunable gain of 1
 * Block '<S22>/Gain1' : Eliminated nontunable gain of 1
 * Block '<S29>/Gain' : Eliminated nontunable gain of 1
 * Block '<S36>/Gain' : Eliminated nontunable gain of 1
 * Block '<S4>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S55>/Conversion' : Eliminate redundant data type conversion
 * Block '<S60>/Conversion' : Eliminate redundant data type conversion
 * Block '<S63>/Reshape' : Reshape block reduction
 * Block '<S42>/ReshapeX0' : Reshape block reduction
 * Block '<S42>/Reshapeu' : Reshape block reduction
 * Block '<S42>/Reshapexhat' : Reshape block reduction
 * Block '<S42>/Reshapey' : Reshape block reduction
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'drone_algorithm'
 * '<S1>'   : 'drone_algorithm/POS_PID '
 * '<S2>'   : 'drone_algorithm/kf_filiter'
 * '<S3>'   : 'drone_algorithm/POS_PID /PID'
 * '<S4>'   : 'drone_algorithm/POS_PID /Subsystem'
 * '<S5>'   : 'drone_algorithm/POS_PID /PID/MATLAB Function1'
 * '<S6>'   : 'drone_algorithm/POS_PID /PID/MATLAB Function2'
 * '<S7>'   : 'drone_algorithm/POS_PID /PID/paralle_pid'
 * '<S8>'   : 'drone_algorithm/POS_PID /PID/pos_z_pid'
 * '<S9>'   : 'drone_algorithm/POS_PID /PID/vertical_pid'
 * '<S10>'  : 'drone_algorithm/POS_PID /PID/yaw_pid'
 * '<S11>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/Kd_adaptive'
 * '<S12>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/Ki_adaptive'
 * '<S13>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/Kp_adaptive'
 * '<S14>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_D'
 * '<S15>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_I'
 * '<S16>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_P'
 * '<S17>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_I/梯形积分'
 * '<S18>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/Kd_adaptive'
 * '<S19>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/Ki_adaptive'
 * '<S20>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/Kp_adaptive'
 * '<S21>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_D'
 * '<S22>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_I'
 * '<S23>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_P'
 * '<S24>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_I/梯形积分'
 * '<S25>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/Kd_adaptive'
 * '<S26>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/Ki_adaptive'
 * '<S27>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/Kp_adaptive'
 * '<S28>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_D'
 * '<S29>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_I'
 * '<S30>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_P'
 * '<S31>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_I/梯形积分'
 * '<S32>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/Kd_adaptive'
 * '<S33>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/Ki_adaptive'
 * '<S34>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/Kp_adaptive'
 * '<S35>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_D'
 * '<S36>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_I'
 * '<S37>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_P'
 * '<S38>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_I/梯形积分'
 * '<S39>'  : 'drone_algorithm/POS_PID /Subsystem/MATLAB Function'
 * '<S40>'  : 'drone_algorithm/POS_PID /Subsystem/MATLAB Function3'
 * '<S41>'  : 'drone_algorithm/POS_PID /Subsystem/MATLAB Function4'
 * '<S42>'  : 'drone_algorithm/kf_filiter/Kalman Filter'
 * '<S43>'  : 'drone_algorithm/kf_filiter/vel_sensor_task'
 * '<S44>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculatePL'
 * '<S45>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculateYhat'
 * '<S46>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CovarianceOutputConfigurator'
 * '<S47>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionA'
 * '<S48>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionB'
 * '<S49>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionC'
 * '<S50>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionD'
 * '<S51>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionEnable'
 * '<S52>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionG'
 * '<S53>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionH'
 * '<S54>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionN'
 * '<S55>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionP'
 * '<S56>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionP0'
 * '<S57>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionQ'
 * '<S58>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionR'
 * '<S59>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionReset'
 * '<S60>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionX'
 * '<S61>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionX0'
 * '<S62>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionu'
 * '<S63>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Observer'
 * '<S64>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ReducedQRN'
 * '<S65>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Reset'
 * '<S66>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Reshapeyhat'
 * '<S67>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionP0'
 * '<S68>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionQ'
 * '<S69>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionR'
 * '<S70>'  : 'drone_algorithm/kf_filiter/Kalman Filter/UseCurrentEstimator'
 * '<S71>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkA'
 * '<S72>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkB'
 * '<S73>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkC'
 * '<S74>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkD'
 * '<S75>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkEnable'
 * '<S76>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkG'
 * '<S77>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkH'
 * '<S78>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkN'
 * '<S79>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkP0'
 * '<S80>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkQ'
 * '<S81>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkR'
 * '<S82>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkReset'
 * '<S83>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkX0'
 * '<S84>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checku'
 * '<S85>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checky'
 * '<S86>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculatePL/Discrete-Time KF - Calculate PLMZ'
 * '<S87>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculateYhat/Ground'
 * '<S88>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CovarianceOutputConfigurator/decideOutput'
 * '<S89>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CovarianceOutputConfigurator/decideOutput/SqrtUsedFcn'
 * '<S90>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Observer/MeasurementUpdate'
 * '<S91>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionR/ScalarExpansion'
 * '<S92>'  : 'drone_algorithm/kf_filiter/Kalman Filter/UseCurrentEstimator/Enabled Subsystem'
 */
#endif                                 /* drone_algorithm_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
