/*
 * File: mydrone_hal_simulink.h
 *
 * Code generated for Simulink model 'mydrone_hal_simulink'.
 *
 * Model version                  : 1.44
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Fri Dec 11 17:57:17 2026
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
#include "math.h"
#endif                               /* mydrone_hal_simulink_COMMON_INCLUDES_ */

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

/* Forward declaration for rtModel */
typedef struct tag_RTM_mydrone_hal_simulink_T RT_MODEL_mydrone_hal_simulink_T;

/* Block signals (default storage) */
typedef struct {
  uint8_T R_state;                     /* '<S1>/vel_sensor_task' */
} B_mydrone_hal_simulink_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T MemoryP_DSTATE[4];          /* '<S3>/MemoryP' */
  real32_T MemoryX_DSTATE[2];          /* '<S3>/MemoryX' */
  real32_T UnitDelay1_DSTATE;          /* '<S8>/Unit Delay1' */
  real32_T UnitDelay_DSTATE;           /* '<S8>/Unit Delay' */
  real32_T UnitDelay_DSTATE_j;         /* '<S64>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_a;        /* '<S7>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_f;         /* '<S7>/Unit Delay' */
  real32_T UnitDelay_DSTATE_fk;        /* '<S61>/Unit Delay' */
  real32_T UnitDelay1_DSTATE_a4;       /* '<S9>/Unit Delay1' */
  real32_T UnitDelay_DSTATE_n;         /* '<S67>/Unit Delay' */
  real32_T Memory_PreviousInput;       /* '<S63>/Memory' */
  real32_T Memory_PreviousInput_e;     /* '<S60>/Memory' */
  real32_T start_point[2];             /* '<S1>/MATLAB Function' */
  real32_T last_target_point[2];       /* '<S1>/MATLAB Function' */
  real32_T theta_1_c;                  /* '<S1>/MATLAB Function' */
  real32_T modulus;                    /* '<S1>/MATLAB Function' */
  int16_T Memory_PreviousInput_a;      /* '<S66>/Memory' */
  uint8_T is_active_c3_mydrone_hal_simuli;/* '<S1>/vel_sensor_task' */
  uint8_T is_c3_mydrone_hal_simulink;  /* '<S1>/vel_sensor_task' */
  boolean_T icLoad;                    /* '<S3>/MemoryP' */
  boolean_T icLoad_a;                  /* '<S3>/MemoryX' */
} DW_mydrone_hal_simulink_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real32_T Gain;                 /* '<S60>/Gain' */
  const real32_T Gain_l;               /* '<S63>/Gain' */
  const real32_T Gain_f;               /* '<S66>/Gain' */
} ConstB_mydrone_hal_simulink_T;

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
   *   '<S3>/A'
   *   '<S3>/G'
   */
  real32_T pooled3[4];

  /* Computed Parameter: C_Value
   * Referenced by: '<S3>/C'
   */
  real32_T C_Value[8];

  /* Computed Parameter: Q_Value
   * Referenced by: '<S3>/Q'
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
  real32_T target_x;                   /* '<Root>/In13' */
  real32_T target_y;                   /* '<Root>/In14' */
  real32_T target_z;                   /* '<Root>/In15' */
  real32_T target_yaw;                 /* '<Root>/In16' */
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
  int16_T body_vel[2];                 /* '<Root>/body_vel' */
  real32_T world_vel_z;                /* '<Root>/world_vel_z' */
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
extern const ConstB_mydrone_hal_simulink_T mydrone_hal_simulink_ConstB;/* constant block i/o */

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
extern real32_T vel[2];                /* '<S1>/Signal Conversion' */
extern real32_T world_vel[2];          /* '<S1>/MATLAB Function1' */
extern real32_T theta_1;               /* '<S1>/MATLAB Function' */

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
 * Block '<S14>/Data Type Duplicate' : Unused code path elimination
 * Block '<S15>/Data Type Duplicate' : Unused code path elimination
 * Block '<S16>/Data Type Duplicate' : Unused code path elimination
 * Block '<S17>/Data Type Duplicate' : Unused code path elimination
 * Block '<S19>/Data Type Duplicate' : Unused code path elimination
 * Block '<S20>/Data Type Duplicate' : Unused code path elimination
 * Block '<S21>/Data Type Duplicate' : Unused code path elimination
 * Block '<S22>/Data Type Duplicate' : Unused code path elimination
 * Block '<S23>/Data Type Duplicate' : Unused code path elimination
 * Block '<S24>/Data Type Duplicate' : Unused code path elimination
 * Block '<S27>/Data Type Duplicate' : Unused code path elimination
 * Block '<S28>/Data Type Duplicate' : Unused code path elimination
 * Block '<S48>/CheckSignalProperties' : Unused code path elimination
 * Block '<S51>/CheckSignalProperties' : Unused code path elimination
 * Block '<S52>/CheckSignalProperties' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope3' : Unused code path elimination
 * Block '<S22>/Conversion' : Eliminate redundant data type conversion
 * Block '<S27>/Conversion' : Eliminate redundant data type conversion
 * Block '<S30>/Reshape' : Reshape block reduction
 * Block '<S3>/ReshapeX0' : Reshape block reduction
 * Block '<S3>/Reshapeu' : Reshape block reduction
 * Block '<S3>/Reshapexhat' : Reshape block reduction
 * Block '<S3>/Reshapey' : Reshape block reduction
 * Block '<S61>/Gain' : Eliminated nontunable gain of 1
 * Block '<S64>/Gain' : Eliminated nontunable gain of 1
 * Block '<S67>/Gain' : Eliminated nontunable gain of 1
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
 * '<S3>'   : 'mydrone_hal_simulink/10ms_task/Kalman Filter'
 * '<S4>'   : 'mydrone_hal_simulink/10ms_task/MATLAB Function'
 * '<S5>'   : 'mydrone_hal_simulink/10ms_task/MATLAB Function1'
 * '<S6>'   : 'mydrone_hal_simulink/10ms_task/MATLAB Function2'
 * '<S7>'   : 'mydrone_hal_simulink/10ms_task/pos_pid_paralle '
 * '<S8>'   : 'mydrone_hal_simulink/10ms_task/pos_pid_vertical'
 * '<S9>'   : 'mydrone_hal_simulink/10ms_task/pos_pid_y1'
 * '<S10>'  : 'mydrone_hal_simulink/10ms_task/vel_sensor_task'
 * '<S11>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculatePL'
 * '<S12>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculateYhat'
 * '<S13>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CovarianceOutputConfigurator'
 * '<S14>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionA'
 * '<S15>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionB'
 * '<S16>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionC'
 * '<S17>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionD'
 * '<S18>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionEnable'
 * '<S19>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionG'
 * '<S20>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionH'
 * '<S21>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionN'
 * '<S22>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionP'
 * '<S23>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionP0'
 * '<S24>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionQ'
 * '<S25>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionR'
 * '<S26>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionReset'
 * '<S27>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionX'
 * '<S28>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionX0'
 * '<S29>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/DataTypeConversionu'
 * '<S30>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Observer'
 * '<S31>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ReducedQRN'
 * '<S32>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Reset'
 * '<S33>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Reshapeyhat'
 * '<S34>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionP0'
 * '<S35>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionQ'
 * '<S36>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionR'
 * '<S37>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/UseCurrentEstimator'
 * '<S38>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkA'
 * '<S39>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkB'
 * '<S40>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkC'
 * '<S41>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkD'
 * '<S42>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkEnable'
 * '<S43>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkG'
 * '<S44>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkH'
 * '<S45>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkN'
 * '<S46>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkP0'
 * '<S47>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkQ'
 * '<S48>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkR'
 * '<S49>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkReset'
 * '<S50>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checkX0'
 * '<S51>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checku'
 * '<S52>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/checky'
 * '<S53>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculatePL/Discrete-Time KF - Calculate PLMZ'
 * '<S54>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CalculateYhat/Ground'
 * '<S55>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CovarianceOutputConfigurator/decideOutput'
 * '<S56>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/CovarianceOutputConfigurator/decideOutput/SqrtUsedFcn'
 * '<S57>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/Observer/MeasurementUpdate'
 * '<S58>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/ScalarExpansionR/ScalarExpansion'
 * '<S59>'  : 'mydrone_hal_simulink/10ms_task/Kalman Filter/UseCurrentEstimator/Enabled Subsystem'
 * '<S60>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_paralle /PID_D'
 * '<S61>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_paralle /PID_I'
 * '<S62>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_paralle /PID_P'
 * '<S63>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_vertical/PID_D'
 * '<S64>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_vertical/PID_I'
 * '<S65>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_vertical/PID_P'
 * '<S66>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_y1/PID_D'
 * '<S67>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_y1/PID_I'
 * '<S68>'  : 'mydrone_hal_simulink/10ms_task/pos_pid_y1/PID_P'
 */
#endif                                 /* mydrone_hal_simulink_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
