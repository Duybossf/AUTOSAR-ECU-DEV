/**
 * @file    Adc.h
 * @brief   ADC driver public interface for AUTOSAR Classic Platform.
 * @author  Duy Dang
 * @date    15-06-2026
 * @version v1.0.0
 */

#ifndef ADC_H
#define ADC_H

/*******************************************************************************
 * Includes
 ******************************************************************************/
#include <Std_Types.h>

/*******************************************************************************
 * Type Definitions
 ******************************************************************************/

/**
 * Numeric ID of an ADC channel group.
 */
typedef uint8 Adc_GroupType;

/**
 * Numeric ID of an ADC channel.
 */
typedef uint8 Adc_ChannelType;

/**
 * Type for reading converted values of a channel group.
 *
 * The value is raw ADC data without further scaling. Alignment depends on the
 * ADC_RESULT_ALIGNMENT precompile switch.
 */
typedef uint16 Adc_ValueGroupType;

/**
 * Current conversion status of the requested ADC channel group.
 */
typedef enum
{
    ADC_IDLE = 0x00U,       /* Group conversion has not started. */
    ADC_BUSY,               /* Group conversion is running. */
    ADC_COMPLETED,          /* One conversion round has completed. */
    ADC_STREAM_COMPLETED    /* Streaming result buffer is full. */
} Adc_StatusType;

/**
 * Trigger source for an ADC channel group.
 */
typedef enum
{
    ADC_TRIGG_SRC_SW = 0x00U,   /* Group is triggered by software. */
    ADC_TRIGG_SRC_HW           /* Group is triggered by hardware. */
} Adc_TriggerSourceType;

/**
 * Conversion mode for an ADC channel group.
 */
typedef enum
{
    ADC_CONV_MODE_ONESHOT = 0x00U,
    ADC_CONV_MODE_CONTINUOUS
} Adc_GroupConvModeType;

/**
 * Priority level of the channel group. Lowest priority is 0.
 */
typedef uint8 Adc_GroupPriorityType;

/**
 * Number of group conversions in streaming access mode.
 *
 * In single access mode, this value is 1.
 */
typedef uint16 Adc_StreamNumSampleType;

/**
 * Streaming access mode buffer type.
 */
typedef enum
{
    ADC_STREAM_BUFFER_LINEAR = 0x00U,   /* Stop when the stream buffer is full. */
    ADC_STREAM_BUFFER_CIRCULAR          /* Continue by wrapping around the buffer. */
} Adc_StreamBufferModeType;

/**
 * Access mode to group conversion results.
 */
typedef enum
{
    ADC_ACCESS_MODE_SINGLE = 0x00U,     /* Single value access mode. */
    ADC_ACCESS_MODE_STREAMING           /* Streaming access mode. */
} Adc_GroupAccessModeType;

/**
 * Hardware trigger edge used to start a conversion.
 */
typedef enum
{
    ADC_HW_TRIG_RISING_EDGE = 0x00U,
    ADC_HW_TRIG_FALLING_EDGE,
    ADC_HW_TRIG_BOTH_EDGES
} Adc_HwTriggerSignalType;

/**
 * Reload value of the ADC module embedded timer, if supported by hardware.
 */
typedef uint16 Adc_HwTriggerTimerType;

/**
 * ADC prioritization mechanism.
 */
typedef enum
{
    ADC_PRIORITY_NONE = 0x00U,  /* Priority mechanism is not available. */
    ADC_PRIORITY_HW,            /* Hardware priority mechanism is available. */
    ADC_PRIORITY_HW_SW          /* Hardware and software priority are available. */
} Adc_PriorityImplementationType;

/**
 * Replacement mechanism used when a group conversion is interrupted by a higher
 * priority group.
 */
typedef enum
{
    ADC_GROUP_REPL_ABORT_RESTART = 0x00U,
    ADC_GROUP_REPL_SUSPEND_RESUME
} Adc_GroupReplacementType;

/**
 * Active limit checking range selection.
 */
typedef enum
{
    ADC_RANGE_UNDER_LOW = 0x00U,    /* Below low limit, including low limit. */
    ADC_RANGE_BETWEEN,              /* Between low and high limits, including high limit. */
    ADC_RANGE_OVER_HIGH,            /* Above high limit. */
    ADC_RANGE_ALWAYS,               /* Complete range. */
    ADC_RANGE_NOT_UNDER_LOW,        /* Above low limit. */
    ADC_RANGE_NOT_BETWEEN,          /* Above high limit or below low limit. */
    ADC_RANGE_NOT_OVER_HIGH         /* Below high limit. */
} Adc_ChannelRangeSelectType;

/**
 * Alignment of ADC raw results in the result buffer.
 */
typedef enum
{
    ADC_ALIGN_LEFT = 0x00U,
    ADC_ALIGN_RIGHT
} Adc_ResultAlignmentType;

/**
 * ADC power state currently active or selected as target state.
 */
typedef uint8 Adc_PowerStateType;

/**
 * Result of requests related to power state transitions.
 */
typedef enum
{
    ADC_SERVICE_ACCEPTED = 0x00U,   /* Power state change executed. */
    ADC_NOT_INIT,                   /* ADC module is not initialized. */
    ADC_SEQUENCE_ERROR,             /* Wrong API call sequence. */
    ADC_HW_FAILURE,                 /* Hardware failure prevents the state change. */
    ADC_POWER_STATE_NOT_SUPP,       /* Requested power state is not supported. */
    ADC_TRANS_NOT_POSSIBLE          /* Requested transition is not possible now. */
} Adc_PowerStateRequestResultType;

/**
 * ADC channel group configuration.
 */
typedef struct
{
    uint8 groupID;
} Adc_GroupConfigType;

/**
 * ADC driver initialization configuration.
 */
typedef struct
{
    const Adc_GroupConfigType* GroupConfigPtr;
    uint8 numOfGroup;
} Adc_ConfigType;

/*******************************************************************************
 * Function Declarations
 ******************************************************************************/

/**
 * @brief Initializes the ADC hardware units and driver.
 *
 * @param[in] ConfigPtr Pointer to configuration set in Variant PB.
 */
void Adc_Init(const Adc_ConfigType* ConfigPtr);

/**
 * @brief Initializes result buffer pointer for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 * @param[in] DataBufferPtr Pointer to result data buffer.
 *
 * @return E_OK if the result buffer was initialized, otherwise E_NOT_OK.
 */
Std_ReturnType Adc_SetupResultBuffer(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr);

/**
 * @brief De-initializes the ADC driver.
 */
void Adc_DeInit(void);

/**
 * @brief Starts conversion for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 */
void Adc_StartGroupConversion(Adc_GroupType Group);

/**
 * @brief Stops conversion for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 */
void Adc_StopGroupConversion(Adc_GroupType Group);

/**
 * @brief Reads the latest conversion result of an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 * @param[out] DataBufferPtr Pointer to result data buffer.
 *
 * @return E_OK if data was read, otherwise E_NOT_OK.
 */
Std_ReturnType Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr);

/**
 * @brief Enables the hardware trigger for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 */
void Adc_EnableHardwareTrigger(Adc_GroupType Group);

/**
 * @brief Disables the hardware trigger for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 */
void Adc_DisableHardwareTrigger(Adc_GroupType Group);

/**
 * @brief Enables the notification callback for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 */
void Adc_EnableGroupNotification(Adc_GroupType Group);

/**
 * @brief Disables the notification callback for an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 */
void Adc_DisableGroupNotification(Adc_GroupType Group);

/**
 * @brief Gets the current status of an ADC channel group.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 *
 * @return Current group status.
 */
Adc_StatusType Adc_GetGroupStatus(Adc_GroupType Group);

/**
 * @brief Gets the latest stream result pointer and number of valid samples.
 *
 * @param[in] Group Numeric ID of requested ADC channel group.
 * @param[out] PtrToSamplePtr Pointer receiving latest sample pointer.
 *
 * @return Number of valid samples currently available.
 */
Adc_StreamNumSampleType Adc_GetStreamLastPointer(
    Adc_GroupType Group,
    Adc_ValueGroupType** PtrToSamplePtr);

/**
 * @brief Gets ADC driver version information.
 *
 * @param[out] VersionInfo Pointer to version information storage.
 */
void Adc_GetVersionInfo(Std_VersionInfoType* VersionInfo);

/**
 * @brief Applies a prepared ADC power state transition.
 *
 * @param[out] Result Pointer receiving power state request result.
 *
 * @return E_OK if the transition was applied, otherwise E_NOT_OK.
 */
Std_ReturnType Adc_SetPowerState(Adc_PowerStateRequestResultType* Result);

/**
 * @brief Gets the current ADC power state.
 *
 * @param[out] CurrentPowerState Pointer receiving current power state.
 * @param[out] Result Pointer receiving power state request result.
 *
 * @return E_OK if the state was read, otherwise E_NOT_OK.
 */
Std_ReturnType Adc_GetCurrentPowerState(
    Adc_PowerStateType* CurrentPowerState,
    Adc_PowerStateRequestResultType* Result);

/**
 * @brief Gets the prepared ADC target power state.
 *
 * @param[out] TargetPowerState Pointer receiving target power state.
 * @param[out] Result Pointer receiving power state request result.
 *
 * @return E_OK if the state was read, otherwise E_NOT_OK.
 */
Std_ReturnType Adc_GetTargetPowerState(
    Adc_PowerStateType* TargetPowerState,
    Adc_PowerStateRequestResultType* Result);

/**
 * @brief Prepares an ADC target power state.
 *
 * @param[in] PowerState Target power state to prepare.
 * @param[out] Result Pointer receiving power state request result.
 *
 * @return E_OK if the state was prepared, otherwise E_NOT_OK.
 */
Std_ReturnType Adc_PreparePowerState(
    Adc_PowerStateType PowerState,
    Adc_PowerStateRequestResultType* Result);

/**
 * @brief Handles asynchronous ADC power state transitions.
 */
void Adc_Main_PowerTransitionManager(void);

#endif /* ADC_H */
