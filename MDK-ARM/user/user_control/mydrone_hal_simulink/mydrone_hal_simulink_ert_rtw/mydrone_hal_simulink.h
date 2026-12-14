/*
 * File: mydrone_hal_simulink.h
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

#ifndef mydrone_hal_simulink_h_
#define mydrone_hal_simulink_h_
#ifndef mydrone_hal_simulink_COMMON_INCLUDES_
#define mydrone_hal_simulink_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                               /* mydrone_hal_simulink_COMMON_INCLUDES_ */

#include "mydrone_hal_simulink_types.h"
#include "pos_pid.h"
#include "rtGetNaN.h"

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

/* Block signals (default storage) */
typedef struct {
  int16_T Merge[4];                    /* '<S3>/Merge' */
  uint8_T R_state;                     /* '<S1>/vel_sensor_task' */
  boolean_T center_stable;             /* '<S58>/MATLAB Function3' */
  boolean_T alt_stable;                /* '<S58>/MATLAB Function3' */
  boolean_T yaw_stable;                /* '<S58>/MATLAB Function3' */
} B_mydrone_hal_simulink_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T MemoryP_DSTATE[4];          /* '<S4>/MemoryP' */
  real32_T MemoryX_DSTATE[2];          /* '<S4>/MemoryX' */
  uint8_T is_active_c6_mydrone_hal_simuli;/* '<S1>/vel_sensor_task' */
  uint8_T is_c6_mydrone_hal_simulink;  /* '<S1>/vel_sensor_task' */
  boolean_T icLoad;                    /* '<S4>/MemoryP' */
  boolean_T icLoad_a;                  /* '<S4>/MemoryX' */
  DW_pos_pid_T POS_PID;                /* '<S3>/POS_PID ' */
} DW_mydrone_hal_simulink_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Computed Parameter: Constant3_Value
   * Referenced by: '<S1>/Constant3'
   */
  real32_T Constant3_Value[16];

  /* Computed Parameter: Constant4_Value
   * Referenced by: '<S1>/Constant4'
   */
  real32_T Constant4_Value[16];

  /* Computed Parameter: Constant5_Value
   * Referenced by: '<S1>/Constant5'
   */
  real32_T Constant5_Value[16];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S4>/A'
   *   '<S4>/G'
   */
  real32_T pooled2[4];

  /* Computed Parameter: C_Value
   * Referenced by: '<S4>/C'
   */
  real32_T C_Value[8];

  /* Computed Parameter: Q_Value
   * Referenced by: '<S4>/Q'
   */
  real32_T Q_Value[4];
} ConstP_mydrone_hal_simulink_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  boolean_T of_work_status;            /* '<Root>/In6' */
  boolean_T of1_state;                 /* '<Root>/In12' */
  int16_T of1_velx;                    /* '<Root>/In7' */
  int16_T of1_vely;                    /* '<Root>/In8' */
  uint32_T of_distance;                /* '<Root>/In9' */
  int16_T radar_velx;                  /* '<Root>/In1' */
  int16_T radar_vely;                  /* '<Root>/In2' */
  int16_T radar_velz;                  /* '<Root>/In3' */
  int16_T radar_posx;                  /* '<Root>/In4' */
  int16_T radar_posz;                  /* '<Root>/In10' */
  int16_T radar_posy;                  /* '<Root>/In11' */
  boolean_T vel_lost;                  /* '<Root>/In5' */
  real32_T a;                          /* '<Root>/a' */
  int16_T target_x;                    /* '<Root>/In13' */
  int16_T target_y;                    /* '<Root>/In14' */
  int16_T target_z;                    /* '<Root>/In15' */
  int16_T target_yaw;                  /* '<Root>/In16' */
  real32_T qw;                         /* '<Root>/In17' */
  real32_T qx;                         /* '<Root>/In18' */
  real32_T qy;                         /* '<Root>/In19' */
  real32_T qz;                         /* '<Root>/In20' */
} ExtU_mydrone_hal_simulink_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T fused_velx;                 /* '<Root>/fused_velx' */
  real32_T fused_vely;                 /* '<Root>/fused_vely' */
  real32_T b;                          /* '<Root>/b' */
  boolean_T center_stable;             /* '<Root>/center_stable' */
  boolean_T alt_stable;                /* '<Root>/alt_stable' */
  boolean_T yaw_stable;                /* '<Root>/yaw_stable' */
  int16_T body_vel[4];                 /* '<Root>/body_vel' */
} ExtY_mydrone_hal_simulink_T;

/* Real-time Model Data Structure */
struct tag_RTM_mydrone_hal_simulink_T {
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
extern B_mydrone_hal_simulink_T mydrone_hal_simulink_B;

/* Block states (default storage) */
extern DW_mydrone_hal_simulink_T mydrone_hal_simulink_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_mydrone_hal_simulink_T mydrone_hal_simulink_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_mydrone_hal_simulink_T mydrone_hal_simulink_Y;

/* Constant parameters (default storage) */
extern const ConstP_mydrone_hal_simulink_T mydrone_hal_simulink_ConstP;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T vel[2];                /* '<S57>/Signal Conversion' */
extern real32_T theta_1;               /* '<S58>/MATLAB Function' */
extern real32_T world_vel[2];          /* '<S57>/MATLAB Function1' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T paralle_integrator_max;/* Variable: paralle_integrator_max
                                        * Referenced by:
                                        *   '<S66>/Saturation'
                                        *   '<S69>/Saturation'
                                        */
extern uint8_T enable_vel;             /* Variable: enable_vel
                                        * Referenced by: '<S3>/Constant1'
                                        */

/* Model entry point functions */
extern void mydrone_hal_simulink_initialize(void);
extern void mydrone_hal_simulink_step0(void);/* Sample time: [0.001s, 0.0s] */
extern void mydrone_hal_simulink_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void mydrone_hal_simulink_terminate(void);

/* Real-time Model object */
extern RT_MODEL_mydrone_hal_simulink_T *const mydrone_hal_simulink_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S9>/Data Type Duplicate' : Unused code path elimination
 * Block '<S10>/Data Type Duplicate' : Unused code path elimination
 * Block '<S11>/Data Type Duplicate' : Unused code path elimination
 * Block '<S12>/Data Type Duplicate' : Unused code path elimination
 * Block '<S14>/Data Type Duplicate' : Unused code path elimination
 * Block '<S15>/Data Type Duplicate' : Unused code path elimination
 * Block '<S16>/Data Type Duplicate' : Unused code path elimination
 * Block '<S17>/Data Type Duplicate' : Unused code path elimination
 * Block '<S18>/Data Type Duplicate' : Unused code path elimination
 * Block '<S19>/Data Type Duplicate' : Unused code path elimination
 * Block '<S22>/Data Type Duplicate' : Unused code path elimination
 * Block '<S23>/Data Type Duplicate' : Unused code path elimination
 * Block '<S43>/CheckSignalProperties' : Unused code path elimination
 * Block '<S46>/CheckSignalProperties' : Unused code path elimination
 * Block '<S47>/CheckSignalProperties' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope3' : Unused code path elimination
 * Block '<S17>/Conversion' : Eliminate redundant data type conversion
 * Block '<S22>/Conversion' : Eliminate redundant data type conversion
 * Block '<S25>/Reshape' : Reshape block reduction
 * Block '<S4>/ReshapeX0' : Reshape block reduction
 * Block '<S4>/Reshapeu' : Reshape block reduction
 * Block '<S4>/Reshapexhat' : Reshape block reduction
 * Block '<S4>/Reshapey' : Reshape block reduction
 * Block '<S66>/Gain' : Eliminated nontunable gain of 1
 * Block '<S69>/Gain' : Eliminated nontunable gain of 1
 * Block '<S72>/Gain' : Eliminated nontunable gain of 1
 * Block '<S75>/Gain' : Eliminated nontunable gain of 1
 * Block '<S58>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S58>/Constant14' : Unused code path elimination
 * Block '<S58>/Constant15' : Unused code path elimination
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
 * '<Root>' : 'mydrone_hal_simulink'
 * '<S1>'   : 'mydrone_hal_simulink/10ms_task'
 * '<S2>'   : 'mydrone_hal_simulink/1ms_task'
 * '<S3>'   : 'mydrone_hal_simulink/Subsystem'
 * '<S4>'   : 'mydrone_hal_simulink/10ms_task/Kalman Filter'
 * '<S5>'   : 'mydrone_hal_simulink/10ms_task/vel_sensor_task'
 * '<S6>'   : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculatePL'
 * '<S7>'   : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculateYhat'
 * '<S8>'   : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CovarianceOutputConfigurator'
 * '<S9>'   : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionA'
 * '<S10>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionB'
 * '<S11>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionC'
 * '<S12>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionD'
 * '<S13>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionEnable'
 * '<S14>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionG'
 * '<S15>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionH'
 * '<S16>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionN'
 * '<S17>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionP'
 * '<S18>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionP0'
 * '<S19>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionQ'
 * '<S20>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionR'
 * '<S21>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionReset'
 * '<S22>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionX'
 * '<S23>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionX0'
 * '<S24>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionu'
 * '<S25>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Observer'
 * '<S26>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ReducedQRN'
 * '<S27>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Reset'
 * '<S28>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Reshapeyhat'
 * '<S29>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionP0'
 * '<S30>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionQ'
 * '<S31>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionR'
 * '<S32>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/UseCurrentEstimator'
 * '<S33>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkA'
 * '<S34>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkB'
 * '<S35>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkC'
 * '<S36>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkD'
 * '<S37>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkEnable'
 * '<S38>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkG'
 * '<S39>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkH'
 * '<S40>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkN'
 * '<S41>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkP0'
 * '<S42>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkQ'
 * '<S43>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkR'
 * '<S44>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkReset'
 * '<S45>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkX0'
 * '<S46>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checku'
 * '<S47>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checky'
 * '<S48>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculatePL/Discrete-Time KF - Calculate PLMZ'
 * '<S49>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculateYhat/Ground'
 * '<S50>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CovarianceOutputConfigurator/decideOutput'
 * '<S51>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CovarianceOutputConfigurator/decideOutput/SqrtUsedFcn'
 * '<S52>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Observer/MeasurementUpdate'
 * '<S53>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionR/ScalarExpansion'
 * '<S54>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/UseCurrentEstimator/Enabled Subsystem'
 * '<S55>'  : 'mydrone_hal_simulink/Subsystem/Enabled Subsystem'
 * '<S56>'  : 'mydrone_hal_simulink/Subsystem/POS_PID '
 * '<S57>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID'
 * '<S58>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /Subsystem'
 * '<S59>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/MATLAB Function1'
 * '<S60>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/MATLAB Function2'
 * '<S61>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_paralle '
 * '<S62>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_vertical'
 * '<S63>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_z'
 * '<S64>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/yaw_pid'
 * '<S65>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_paralle /PID_D'
 * '<S66>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_paralle /PID_I'
 * '<S67>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_paralle /PID_P'
 * '<S68>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_vertical/PID_D'
 * '<S69>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_vertical/PID_I'
 * '<S70>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_vertical/PID_P'
 * '<S71>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_z/PID_D'
 * '<S72>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_z/PID_I'
 * '<S73>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/pos_pid_z/PID_P'
 * '<S74>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/yaw_pid/PID_D'
 * '<S75>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/yaw_pid/PID_I'
 * '<S76>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /PID/yaw_pid/PID_P'
 * '<S77>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /Subsystem/MATLAB Function'
 * '<S78>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /Subsystem/MATLAB Function3'
 * '<S79>'  : 'mydrone_hal_simulink/Subsystem/POS_PID /Subsystem/MATLAB Function4'
 */
#endif                                 /* mydrone_hal_simulink_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
