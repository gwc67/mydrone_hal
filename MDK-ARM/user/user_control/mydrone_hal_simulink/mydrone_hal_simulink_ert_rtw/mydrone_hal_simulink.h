/*
 * File: mydrone_hal_simulink.h
 *
 * Code generated for Simulink model 'mydrone_hal_simulink'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Fri Nov 20 13:18:45 2026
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
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_mydrone_hal_simulink_T RT_MODEL_mydrone_hal_simulink_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T MemoryX_DSTATE[2];            /* '<S3>/MemoryX' */
  uint8_T is_active_c3_mydrone_hal_simuli;/* '<Root>/vel_sensor_task' */
  uint8_T is_c3_mydrone_hal_simulink;  /* '<Root>/vel_sensor_task' */
  boolean_T icLoad;                    /* '<S3>/MemoryX' */
} DW_mydrone_hal_simulink_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T Reshapey[4];            /* '<S3>/Reshapey' */
} ConstB_mydrone_hal_simulink_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: pInitialization.C
   * Referenced by: '<S3>/C'
   */
  real_T C_Value[8];

  /* Expression: pInitialization.L
   * Referenced by: '<S4>/KalmanGainL'
   */
  real_T KalmanGainL_Value[8];

  /* Expression: pInitialization.M
   * Referenced by: '<S4>/KalmanGainM'
   */
  real_T KalmanGainM_Value[8];
} ConstP_mydrone_hal_simulink_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T Out1;                         /* '<Root>/Out1' */
  real_T fused_vely;                   /* '<Root>/fused_vely' */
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
    } TaskCounters;
  } Timing;
};

/* Block states (default storage) */
extern DW_mydrone_hal_simulink_T mydrone_hal_simulink_DW;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_mydrone_hal_simulink_T mydrone_hal_simulink_Y;
extern const ConstB_mydrone_hal_simulink_T mydrone_hal_simulink_ConstB;/* constant block i/o */

/* Constant parameters (default storage) */
extern const ConstP_mydrone_hal_simulink_T mydrone_hal_simulink_ConstP;

/* Model entry point functions */
extern void mydrone_hal_simulink_initialize(void);
extern void mydrone_hal_simulink_step(void);
extern void mydrone_hal_simulink_terminate(void);

/* Real-time Model object */
extern RT_MODEL_mydrone_hal_simulink_T *const mydrone_hal_simulink_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S47>/Data Type Duplicate' : Unused code path elimination
 * Block '<S48>/Data Type Duplicate' : Unused code path elimination
 * Block '<S49>/Conversion' : Unused code path elimination
 * Block '<S49>/Data Type Duplicate' : Unused code path elimination
 * Block '<S50>/Data Type Duplicate' : Unused code path elimination
 * Block '<S7>/Data Type Duplicate' : Unused code path elimination
 * Block '<S8>/Data Type Duplicate' : Unused code path elimination
 * Block '<S9>/Data Type Duplicate' : Unused code path elimination
 * Block '<S10>/Data Type Duplicate' : Unused code path elimination
 * Block '<S12>/Data Type Duplicate' : Unused code path elimination
 * Block '<S13>/Data Type Duplicate' : Unused code path elimination
 * Block '<S14>/Data Type Duplicate' : Unused code path elimination
 * Block '<S15>/Conversion' : Unused code path elimination
 * Block '<S15>/Data Type Duplicate' : Unused code path elimination
 * Block '<S16>/Data Type Duplicate' : Unused code path elimination
 * Block '<S17>/Data Type Duplicate' : Unused code path elimination
 * Block '<S18>/Data Type Duplicate' : Unused code path elimination
 * Block '<S20>/Data Type Duplicate' : Unused code path elimination
 * Block '<S21>/Data Type Duplicate' : Unused code path elimination
 * Block '<S3>/G' : Unused code path elimination
 * Block '<S3>/H' : Unused code path elimination
 * Block '<S3>/N' : Unused code path elimination
 * Block '<S3>/P0' : Unused code path elimination
 * Block '<S3>/Q' : Unused code path elimination
 * Block '<S3>/R' : Unused code path elimination
 * Block '<S45>/CheckSignalProperties' : Unused code path elimination
 * Block '<S46>/CheckSignalProperties' : Unused code path elimination
 * Block '<S47>/Conversion' : Eliminate redundant data type conversion
 * Block '<S48>/Conversion' : Eliminate redundant data type conversion
 * Block '<S50>/Conversion' : Eliminate redundant data type conversion
 * Block '<S20>/Conversion' : Eliminate redundant data type conversion
 * Block '<S24>/Reshape' : Reshape block reduction
 * Block '<S3>/ReshapeX0' : Reshape block reduction
 * Block '<S3>/Reshapeu' : Reshape block reduction
 * Block '<S3>/Reshapexhat' : Reshape block reduction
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
 * '<S1>'   : 'mydrone_hal_simulink/Function-Call Subsystem'
 * '<S2>'   : 'mydrone_hal_simulink/vel_sensor_task'
 * '<S3>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter'
 * '<S4>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculatePL'
 * '<S5>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculateYhat'
 * '<S6>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CovarianceOutputConfigurator'
 * '<S7>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionA'
 * '<S8>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionB'
 * '<S9>'   : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionC'
 * '<S10>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionD'
 * '<S11>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionEnable'
 * '<S12>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionG'
 * '<S13>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionH'
 * '<S14>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionN'
 * '<S15>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionP'
 * '<S16>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionP0'
 * '<S17>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionQ'
 * '<S18>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionR'
 * '<S19>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionReset'
 * '<S20>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionX'
 * '<S21>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionX0'
 * '<S22>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/DataTypeConversionu'
 * '<S23>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/MemoryP'
 * '<S24>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/Observer'
 * '<S25>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/ReducedQRN'
 * '<S26>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/Reset'
 * '<S27>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/Reshapeyhat'
 * '<S28>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/ScalarExpansionP0'
 * '<S29>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/ScalarExpansionQ'
 * '<S30>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/ScalarExpansionR'
 * '<S31>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/UseCurrentEstimator'
 * '<S32>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkA'
 * '<S33>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkB'
 * '<S34>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkC'
 * '<S35>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkD'
 * '<S36>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkEnable'
 * '<S37>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkG'
 * '<S38>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkH'
 * '<S39>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkN'
 * '<S40>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkP0'
 * '<S41>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkQ'
 * '<S42>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkR'
 * '<S43>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkReset'
 * '<S44>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checkX0'
 * '<S45>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checku'
 * '<S46>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/checky'
 * '<S47>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculatePL/DataTypeConversionL'
 * '<S48>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculatePL/DataTypeConversionM'
 * '<S49>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculatePL/DataTypeConversionP'
 * '<S50>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculatePL/DataTypeConversionZ'
 * '<S51>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculatePL/Ground'
 * '<S52>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CalculateYhat/Ground'
 * '<S53>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CovarianceOutputConfigurator/decideOutput'
 * '<S54>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/CovarianceOutputConfigurator/decideOutput/SqrtUsedFcn'
 * '<S55>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/Observer/MeasurementUpdate'
 * '<S56>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/ReducedQRN/Ground'
 * '<S57>'  : 'mydrone_hal_simulink/Function-Call Subsystem/Kalman Filter/UseCurrentEstimator/Enabled Subsystem'
 */
#endif                                 /* mydrone_hal_simulink_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
