/*
 * File: drone_algorithm.h
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.78
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Sat Dec 19 17:40:12 2026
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
#include "dkf_filiter.h"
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
                                                                  * '<S16>/Saturation'
                                                                  * '<S23>/Saturation'
                                                                  * '<S30>/Saturation'
                                                                  */

/* Block signals (default storage) */
typedef struct {
  B_vel_fusion_task_T kf_filiter;      /* '<Root>/kf_filiter' */
} B_drone_algorithm_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  DW_vel_fusion_task_T kf_filiter;     /* '<Root>/kf_filiter' */
  DW_pos_pid_T POS_PID;                /* '<Root>/POS_PID ' */
  DW_dkf_filiter_T sf_MATLABFunction;  /* '<Root>/MATLAB Function' */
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
   *   '<S33>/Constant1'
   *   '<S34>/Constant1'
   *   '<S35>/Constant1'
   */
  real32_T pooled2[4];

  /* Computed Parameter: Constant3_Value
   * Referenced by: '<S3>/Constant3'
   */
  real32_T Constant3_Value[16];

  /* Computed Parameter: Constant4_Value
   * Referenced by: '<S3>/Constant4'
   */
  real32_T Constant4_Value[16];

  /* Computed Parameter: Constant5_Value
   * Referenced by: '<S3>/Constant5'
   */
  real32_T Constant5_Value[16];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S43>/A'
   *   '<S43>/G'
   */
  real32_T pooled6[4];

  /* Computed Parameter: C_Value
   * Referenced by: '<S43>/C'
   */
  real32_T C_Value[8];

  /* Computed Parameter: Q_Value
   * Referenced by: '<S43>/Q'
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
  real32_T a_imu[2];                   /* '<Root>/a_imu' */
  uint8_T flag_flow;                   /* '<Root>/flag_flow' */
  uint8_T flag_radar;                  /* '<Root>/flag_radar' */
} ExtU_drone_algorithm_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  int16_T fused_velx;                  /* '<Root>/fused_velx' */
  int16_T fused_vely;                  /* '<Root>/fused_vely' */
  stable_T body_vel;                   /* '<Root>/body_vel' */
  body_vel_T stable;                   /* '<Root>/stable' */
  int16_T vx_est;                      /* '<Root>/vx_est' */
  int16_T vy_est;                      /* '<Root>/vy_est' */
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
extern real32_T vel[2];                /* '<S4>/Signal Conversion' */
extern real32_T lenght_err;            /* '<S5>/MATLAB Function3' */
extern real32_T theta_1;               /* '<S5>/MATLAB Function' */
extern real32_T world_vel[2];          /* '<S4>/MATLAB Function1' */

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
                                        *   '<S13>/Constant3'
                                        *   '<S27>/Constant3'
                                        */
extern real32_T pos_pid_kp;            /* Variable: pos_pid_kp
                                        * Referenced by:
                                        *   '<S14>/Constant'
                                        *   '<S28>/Constant'
                                        */
extern real32_T pos_pid_z_ki;          /* Variable: pos_pid_z_ki
                                        * Referenced by: '<S20>/Constant3'
                                        */
extern real32_T pos_pid_z_kp;          /* Variable: pos_pid_z_kp
                                        * Referenced by: '<S21>/Constant'
                                        */
extern real32_T pos_yaw_ki;            /* Variable: pos_yaw_ki
                                        * Referenced by: '<S34>/Constant3'
                                        */
extern real32_T pos_yaw_kp;            /* Variable: pos_yaw_kp
                                        * Referenced by: '<S35>/Constant'
                                        */
extern real32_T vel_intrgral_min;      /* Variable: vel_intrgral_min
                                        * Referenced by:
                                        *   '<S16>/Saturation'
                                        *   '<S23>/Saturation'
                                        *   '<S30>/Saturation'
                                        */
extern real32_T vel_out_max;           /* Variable: vel_out_max
                                        * Referenced by:
                                        *   '<S8>/Saturation'
                                        *   '<S9>/Saturation'
                                        *   '<S10>/Saturation'
                                        *   '<S11>/Saturation'
                                        *   '<S17>/Saturation'
                                        *   '<S24>/Saturation'
                                        *   '<S31>/Saturation'
                                        *   '<S38>/Saturation'
                                        */
extern real32_T vel_out_min;           /* Variable: vel_out_min
                                        * Referenced by:
                                        *   '<S8>/Saturation'
                                        *   '<S9>/Saturation'
                                        *   '<S10>/Saturation'
                                        *   '<S11>/Saturation'
                                        *   '<S17>/Saturation'
                                        *   '<S24>/Saturation'
                                        *   '<S31>/Saturation'
                                        *   '<S38>/Saturation'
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
                                        * '<S12>/Constant2'
                                        * '<S19>/Constant2'
                                        * '<S26>/Constant2'
                                        * '<S33>/Constant2'
                                        */
extern const real32_T ki_gain_table[4];/* Referenced by:
                                        * '<S13>/Constant2'
                                        * '<S20>/Constant2'
                                        * '<S27>/Constant2'
                                        * '<S34>/Constant2'
                                        */
extern const real32_T kp_gain_table[4];/* Referenced by:
                                        * '<S14>/Constant2'
                                        * '<S21>/Constant2'
                                        * '<S28>/Constant2'
                                        * '<S35>/Constant2'
                                        */
extern const real32_T pos_err_table[4];/* Referenced by:
                                        * '<S12>/Constant1'
                                        * '<S13>/Constant1'
                                        * '<S14>/Constant1'
                                        * '<S19>/Constant1'
                                        * '<S20>/Constant1'
                                        * '<S21>/Constant1'
                                        * '<S26>/Constant1'
                                        * '<S27>/Constant1'
                                        * '<S28>/Constant1'
                                        */

/* Real-time Model object */
extern RT_MODEL_drone_algorithm_T *const drone_algorithm_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S48>/Data Type Duplicate' : Unused code path elimination
 * Block '<S49>/Data Type Duplicate' : Unused code path elimination
 * Block '<S50>/Data Type Duplicate' : Unused code path elimination
 * Block '<S51>/Data Type Duplicate' : Unused code path elimination
 * Block '<S53>/Data Type Duplicate' : Unused code path elimination
 * Block '<S54>/Data Type Duplicate' : Unused code path elimination
 * Block '<S55>/Data Type Duplicate' : Unused code path elimination
 * Block '<S56>/Data Type Duplicate' : Unused code path elimination
 * Block '<S57>/Data Type Duplicate' : Unused code path elimination
 * Block '<S58>/Data Type Duplicate' : Unused code path elimination
 * Block '<S61>/Data Type Duplicate' : Unused code path elimination
 * Block '<S62>/Data Type Duplicate' : Unused code path elimination
 * Block '<S82>/CheckSignalProperties' : Unused code path elimination
 * Block '<S85>/CheckSignalProperties' : Unused code path elimination
 * Block '<S86>/CheckSignalProperties' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope1' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope3' : Unused code path elimination
 * Block '<S16>/Gain' : Eliminated nontunable gain of 1
 * Block '<S23>/Gain1' : Eliminated nontunable gain of 1
 * Block '<S30>/Gain' : Eliminated nontunable gain of 1
 * Block '<S37>/Gain' : Eliminated nontunable gain of 1
 * Block '<S5>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S56>/Conversion' : Eliminate redundant data type conversion
 * Block '<S61>/Conversion' : Eliminate redundant data type conversion
 * Block '<S64>/Reshape' : Reshape block reduction
 * Block '<S43>/ReshapeX0' : Reshape block reduction
 * Block '<S43>/Reshapeu' : Reshape block reduction
 * Block '<S43>/Reshapexhat' : Reshape block reduction
 * Block '<S43>/Reshapey' : Reshape block reduction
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
 * '<S1>'   : 'drone_algorithm/MATLAB Function'
 * '<S2>'   : 'drone_algorithm/POS_PID '
 * '<S3>'   : 'drone_algorithm/kf_filiter'
 * '<S4>'   : 'drone_algorithm/POS_PID /PID'
 * '<S5>'   : 'drone_algorithm/POS_PID /Subsystem'
 * '<S6>'   : 'drone_algorithm/POS_PID /PID/MATLAB Function1'
 * '<S7>'   : 'drone_algorithm/POS_PID /PID/MATLAB Function2'
 * '<S8>'   : 'drone_algorithm/POS_PID /PID/paralle_pid'
 * '<S9>'   : 'drone_algorithm/POS_PID /PID/pos_z_pid'
 * '<S10>'  : 'drone_algorithm/POS_PID /PID/vertical_pid'
 * '<S11>'  : 'drone_algorithm/POS_PID /PID/yaw_pid'
 * '<S12>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/Kd_adaptive'
 * '<S13>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/Ki_adaptive'
 * '<S14>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/Kp_adaptive'
 * '<S15>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_D'
 * '<S16>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_I'
 * '<S17>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_P'
 * '<S18>'  : 'drone_algorithm/POS_PID /PID/paralle_pid/PID_I/梯形积分'
 * '<S19>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/Kd_adaptive'
 * '<S20>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/Ki_adaptive'
 * '<S21>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/Kp_adaptive'
 * '<S22>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_D'
 * '<S23>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_I'
 * '<S24>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_P'
 * '<S25>'  : 'drone_algorithm/POS_PID /PID/pos_z_pid/PID_I/梯形积分'
 * '<S26>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/Kd_adaptive'
 * '<S27>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/Ki_adaptive'
 * '<S28>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/Kp_adaptive'
 * '<S29>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_D'
 * '<S30>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_I'
 * '<S31>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_P'
 * '<S32>'  : 'drone_algorithm/POS_PID /PID/vertical_pid/PID_I/梯形积分'
 * '<S33>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/Kd_adaptive'
 * '<S34>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/Ki_adaptive'
 * '<S35>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/Kp_adaptive'
 * '<S36>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_D'
 * '<S37>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_I'
 * '<S38>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_P'
 * '<S39>'  : 'drone_algorithm/POS_PID /PID/yaw_pid/PID_I/梯形积分'
 * '<S40>'  : 'drone_algorithm/POS_PID /Subsystem/MATLAB Function'
 * '<S41>'  : 'drone_algorithm/POS_PID /Subsystem/MATLAB Function3'
 * '<S42>'  : 'drone_algorithm/POS_PID /Subsystem/MATLAB Function4'
 * '<S43>'  : 'drone_algorithm/kf_filiter/Kalman Filter'
 * '<S44>'  : 'drone_algorithm/kf_filiter/vel_sensor_task'
 * '<S45>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculatePL'
 * '<S46>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculateYhat'
 * '<S47>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CovarianceOutputConfigurator'
 * '<S48>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionA'
 * '<S49>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionB'
 * '<S50>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionC'
 * '<S51>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionD'
 * '<S52>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionEnable'
 * '<S53>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionG'
 * '<S54>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionH'
 * '<S55>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionN'
 * '<S56>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionP'
 * '<S57>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionP0'
 * '<S58>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionQ'
 * '<S59>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionR'
 * '<S60>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionReset'
 * '<S61>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionX'
 * '<S62>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionX0'
 * '<S63>'  : 'drone_algorithm/kf_filiter/Kalman Filter/DataTypeConversionu'
 * '<S64>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Observer'
 * '<S65>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ReducedQRN'
 * '<S66>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Reset'
 * '<S67>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Reshapeyhat'
 * '<S68>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionP0'
 * '<S69>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionQ'
 * '<S70>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionR'
 * '<S71>'  : 'drone_algorithm/kf_filiter/Kalman Filter/UseCurrentEstimator'
 * '<S72>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkA'
 * '<S73>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkB'
 * '<S74>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkC'
 * '<S75>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkD'
 * '<S76>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkEnable'
 * '<S77>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkG'
 * '<S78>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkH'
 * '<S79>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkN'
 * '<S80>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkP0'
 * '<S81>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkQ'
 * '<S82>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkR'
 * '<S83>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkReset'
 * '<S84>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checkX0'
 * '<S85>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checku'
 * '<S86>'  : 'drone_algorithm/kf_filiter/Kalman Filter/checky'
 * '<S87>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculatePL/Discrete-Time KF - Calculate PLMZ'
 * '<S88>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CalculateYhat/Ground'
 * '<S89>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CovarianceOutputConfigurator/decideOutput'
 * '<S90>'  : 'drone_algorithm/kf_filiter/Kalman Filter/CovarianceOutputConfigurator/decideOutput/SqrtUsedFcn'
 * '<S91>'  : 'drone_algorithm/kf_filiter/Kalman Filter/Observer/MeasurementUpdate'
 * '<S92>'  : 'drone_algorithm/kf_filiter/Kalman Filter/ScalarExpansionR/ScalarExpansion'
 * '<S93>'  : 'drone_algorithm/kf_filiter/Kalman Filter/UseCurrentEstimator/Enabled Subsystem'
 */
#endif                                 /* drone_algorithm_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
