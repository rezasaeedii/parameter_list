/**
  ******************************************************************************
  * @file    parameter_descriptor.h
  * @brief   Hand written description of one parameter of the parameter list.
  *
  * This file is NOT generated; it defines the shape of the table that the code
  * generator fills in. Whenever a field is added here, the field order in
  * paramgen/src/pl_codegen/codegen/descriptor_layout.py has to be updated as well,
  * because the generated initialiser uses designated initialisers in
  * declaration order (valid in C99 and in C++20).
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 FAS.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef PARAMETER_DESCRIPTOR_H
#define PARAMETER_DESCRIPTOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ----------------------------------------------------------------- */
#include <stdint.h>
#include <stdbool.h>

/* Exported defines --------------------------------------------------------- */
#ifndef float32_t__

#define float32_t__
typedef float   float32_t;

#endif  //float32_t__

#ifndef float64_t__

#define float64_t__
typedef double  float64_t;

#endif  //float64_t__

#ifndef bool_t__

#define bool_t__

typedef bool    bool_t;

#ifndef FALSE
#define FALSE ((bool_t)0)
#endif  //FALSE

#ifndef TRUE
#define TRUE  ((bool_t)1)
#endif  //TRUE

#endif  //bool_t__

/**
 * @brief Compiler independent 'weak' attribute.
 *
 */
#ifndef PARAMETER_LIST_WEAK
#   if defined(__GNUC__) || defined(__clang__) || defined(__ARMCC_VERSION)
#       define PARAMETER_LIST_WEAK  __attribute__((weak))
#   elif defined(__ICCARM__)
#       define PARAMETER_LIST_WEAK  __weak
#   else
#       define PARAMETER_LIST_WEAK
#   endif
#endif  /* PARAMETER_LIST_WEAK */

#ifndef PARAMETER_LIST_UNUSED_
#   define PARAMETER_LIST_UNUSED_(x_)   (void)(x_)
#endif  /* PARAMETER_LIST_UNUSED_ */

/* Exported macros ---------------------------------------------------------- */
/* Exported types ----------------------------------------------------------- */
/**
 * @brief
 *
 */
typedef enum {

    ePARAMETER_DESCRIPTOR_OK = 0,
    ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE,
    ePARAMETER_DESCRIPTOR_ERROR_TYPE,
    ePARAMETER_DESCRIPTOR_ERROR_WRITE,
    ePARAMETER_DESCRIPTOR_ERROR_READ,
    ePARAMETER_DESCRIPTOR_ERROR_INDEX

} eParameterDescriptorStatus;

/**
 * @brief What a parameter is: a monitored value, a setting, or a command.
 *
 */
typedef enum {

    ePARAMETER_TYPE_MONITORING = 0,
    ePARAMETER_TYPE_SETTING,
    ePARAMETER_TYPE_COMMAND,
    /* Reserve values 3..65535 for types from the project drop-down list. */
    ePARAMETER_TYPE_MAX_VALUE = 65535

} eParameterType;


/**
 * @brief Unique identifier for a user of the parameter descriptor system.
 *
 * This enum has 32 members (ePARAMETER_DESCRIPTOR_USER_ID_1 through
 * ePARAMETER_DESCRIPTOR_USER_ID_32). A corresponding enum is defined in
 * smart_data.h -- if this enum is modified, smart_data.h must be
 * updated accordingly.
 *
 * @note ePARAMETER_DESCRIPTOR_USER_ID_QTY is not a valid user ID; it
 *       represents the total number of user IDs.
 */
typedef enum {

    ePARAMETER_DESCRIPTOR_USER_ID_1,   /**< User ID 1 */
    ePARAMETER_DESCRIPTOR_USER_ID_2,   /**< User ID 2 */
    ePARAMETER_DESCRIPTOR_USER_ID_3,   /**< User ID 3 */
    ePARAMETER_DESCRIPTOR_USER_ID_4,   /**< User ID 4 */
    ePARAMETER_DESCRIPTOR_USER_ID_5,   /**< User ID 5 */
    ePARAMETER_DESCRIPTOR_USER_ID_6,   /**< User ID 6 */
    ePARAMETER_DESCRIPTOR_USER_ID_7,   /**< User ID 7 */
    ePARAMETER_DESCRIPTOR_USER_ID_8,   /**< User ID 8 */
    ePARAMETER_DESCRIPTOR_USER_ID_9,   /**< User ID 9 */
    ePARAMETER_DESCRIPTOR_USER_ID_10,  /**< User ID 10 */
    ePARAMETER_DESCRIPTOR_USER_ID_11,  /**< User ID 11 */
    ePARAMETER_DESCRIPTOR_USER_ID_12,  /**< User ID 12 */
    ePARAMETER_DESCRIPTOR_USER_ID_13,  /**< User ID 13 */
    ePARAMETER_DESCRIPTOR_USER_ID_14,  /**< User ID 14 */
    ePARAMETER_DESCRIPTOR_USER_ID_15,  /**< User ID 15 */
    ePARAMETER_DESCRIPTOR_USER_ID_16,  /**< User ID 16 */
    ePARAMETER_DESCRIPTOR_USER_ID_17,  /**< User ID 17 */
    ePARAMETER_DESCRIPTOR_USER_ID_18,  /**< User ID 18 */
    ePARAMETER_DESCRIPTOR_USER_ID_19,  /**< User ID 19 */
    ePARAMETER_DESCRIPTOR_USER_ID_20,  /**< User ID 20 */
    ePARAMETER_DESCRIPTOR_USER_ID_21,  /**< User ID 21 */
    ePARAMETER_DESCRIPTOR_USER_ID_22,  /**< User ID 22 */
    ePARAMETER_DESCRIPTOR_USER_ID_23,  /**< User ID 23 */
    ePARAMETER_DESCRIPTOR_USER_ID_24,  /**< User ID 24 */
    ePARAMETER_DESCRIPTOR_USER_ID_25,  /**< User ID 25 */
    ePARAMETER_DESCRIPTOR_USER_ID_26,  /**< User ID 26 */
    ePARAMETER_DESCRIPTOR_USER_ID_27,  /**< User ID 27 */
    ePARAMETER_DESCRIPTOR_USER_ID_28,  /**< User ID 28 */
    ePARAMETER_DESCRIPTOR_USER_ID_29,  /**< User ID 29 */
    ePARAMETER_DESCRIPTOR_USER_ID_30,  /**< User ID 30 */
    ePARAMETER_DESCRIPTOR_USER_ID_31,  /**< User ID 31 */
    ePARAMETER_DESCRIPTOR_USER_ID_32,  /**< User ID 32 */

    ePARAMETER_DESCRIPTOR_USER_ID_QTY  /**< Total number of user IDs */

} eParameterDescriptorUserId;


/**
 * @brief Full description of one parameter.
 *
 * @note  The fields must stay in this order; the generated table relies on it.
 * @note  One descriptor is exactly one value. An array declaration of N
 *        elements produces N descriptors - PosDrone[0] .. PosDrone[N-1] - each
 *        with its own index and its own log id. There is
 *        deliberately no ArraySize field: the size of the declaration is a
 *        compile time constant and lives in the generated
 *        <NAME>_ARRAY_SIZE macro, not in the table.
 *
 */
typedef struct {

    const char * pName;                         /*!< Parameter path, or NULL when names are disabled. */

    const char * pUserName;                     /*!< The name a person reads (ground station, log). Each value has its own: an element of an array or a field of a structure may differ from the rest. NULL when omitted by the project settings. */

    void * pSmartData;                          /*!< Smart data object holding this one value. An array declaration gives one descriptor per element, each pointing at its own element. */

    eParameterType Type;                        /*!< What the parameter IS: monitoring, a setting, or a command. */

    uint16_t LogId;                             /*!< Identifier the logging sub-system uses for this value. Meaningful only while TagLoggable is TRUE; 0 otherwise. An array takes one consecutive id per element. */

    uint8_t TagSystemName;

    uint32_t TagResetProof;                     /*!< 0 if disabled, otherwise the one-based storage ID in descriptor order. */

    uint8_t TagLoggable;

    uint8_t TagLogEncryption;

    uint8_t TagParamMode;

    uint32_t StorageIndex;                      /*!< Project SETTING slot, zero for other categories. */

    uint32_t Tag1;

    uint32_t Tag2;

    uint32_t Tag3;

    const char * pDescription;                  /*!< Free text description; "" when there is none, never NULL. */

} sParameterDescriptor;

/* Exported functions ------------------------------------------------------- */
void fParameterDescriptor_ParameterWriteCompletedCallback(void* sender, void *pEvArgs);
void fParameterDescriptor_ParameterResetProofWriteCompletedCallback(void* sender, void *pEvArgs);
void fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback(void* sender, void *pEvArgs);
const sParameterDescriptor *fParameterList_GetByIndex(uint16_t index);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                BOOLEAN                                   │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_B8_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_B8_Read(uint16_t index, bool_t * pOutValue);
eParameterDescriptorStatus fParameterList_B8_ReadAndGetTimestampUs(uint16_t index, bool_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_B8_ReadIfChanged(uint16_t index, bool_t * pReferenceValue, bool_t * pOutValue);
eParameterDescriptorStatus fParameterList_B8_ReadIfChangedAndGetTimestampUs(uint16_t index, bool_t * pReferenceValue, bool_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewerThanTimestampUs(uint16_t index, bool_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, bool_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_B8_ReadIfIsUpdatedWithinUs(uint16_t index, bool_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_B8_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, bool_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewForId(uint16_t index, bool_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, bool_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_B8_Write(uint16_t index, bool_t value);
eParameterDescriptorStatus fParameterList_B8_WriteWithTimestampUs(uint16_t index, bool_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_B8_WriteIfChanged(uint16_t index, bool_t value);
eParameterDescriptorStatus fParameterList_B8_WriteIfChangedWithTimestampUs(uint16_t index, bool_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_B8_WriteAndNotify(uint16_t index, bool_t value);
eParameterDescriptorStatus fParameterList_B8_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_B8_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                UINT8_T                                   │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_U8_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_U8_Read(uint16_t index, uint8_t * pOutValue);
eParameterDescriptorStatus fParameterList_U8_ReadAndGetTimestampUs(uint16_t index, uint8_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U8_ReadIfChanged(uint16_t index, uint8_t * pReferenceValue, uint8_t * pOutValue);
eParameterDescriptorStatus fParameterList_U8_ReadIfChangedAndGetTimestampUs(uint16_t index, uint8_t * pReferenceValue, uint8_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewerThanTimestampUs(uint16_t index, uint8_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint8_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U8_ReadIfIsUpdatedWithinUs(uint16_t index, uint8_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_U8_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint8_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewForId(uint16_t index, uint8_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint8_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U8_Write(uint16_t index, uint8_t value);
eParameterDescriptorStatus fParameterList_U8_WriteWithTimestampUs(uint16_t index, uint8_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U8_WriteIfChanged(uint16_t index, uint8_t value);
eParameterDescriptorStatus fParameterList_U8_WriteIfChangedWithTimestampUs(uint16_t index, uint8_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U8_WriteAndNotify(uint16_t index, uint8_t value);
eParameterDescriptorStatus fParameterList_U8_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_U8_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                 INT8_T                                   │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_I8_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_I8_Read(uint16_t index, int8_t * pOutValue);
eParameterDescriptorStatus fParameterList_I8_ReadAndGetTimestampUs(uint16_t index, int8_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I8_ReadIfChanged(uint16_t index, int8_t * pReferenceValue, int8_t * pOutValue);
eParameterDescriptorStatus fParameterList_I8_ReadIfChangedAndGetTimestampUs(uint16_t index, int8_t * pReferenceValue, int8_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewerThanTimestampUs(uint16_t index, int8_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int8_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I8_ReadIfIsUpdatedWithinUs(uint16_t index, int8_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_I8_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int8_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewForId(uint16_t index, int8_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int8_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I8_Write(uint16_t index, int8_t value);
eParameterDescriptorStatus fParameterList_I8_WriteWithTimestampUs(uint16_t index, int8_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I8_WriteIfChanged(uint16_t index, int8_t value);
eParameterDescriptorStatus fParameterList_I8_WriteIfChangedWithTimestampUs(uint16_t index, int8_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I8_WriteAndNotify(uint16_t index, int8_t value);
eParameterDescriptorStatus fParameterList_I8_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_I8_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                UINT16_T                                  │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_U16_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_U16_Read(uint16_t index, uint16_t * pOutValue);
eParameterDescriptorStatus fParameterList_U16_ReadAndGetTimestampUs(uint16_t index, uint16_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U16_ReadIfChanged(uint16_t index, uint16_t * pReferenceValue, uint16_t * pOutValue);
eParameterDescriptorStatus fParameterList_U16_ReadIfChangedAndGetTimestampUs(uint16_t index, uint16_t * pReferenceValue, uint16_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewerThanTimestampUs(uint16_t index, uint16_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint16_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U16_ReadIfIsUpdatedWithinUs(uint16_t index, uint16_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_U16_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint16_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewForId(uint16_t index, uint16_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint16_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U16_Write(uint16_t index, uint16_t value);
eParameterDescriptorStatus fParameterList_U16_WriteWithTimestampUs(uint16_t index, uint16_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U16_WriteIfChanged(uint16_t index, uint16_t value);
eParameterDescriptorStatus fParameterList_U16_WriteIfChangedWithTimestampUs(uint16_t index, uint16_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U16_WriteAndNotify(uint16_t index, uint16_t value);
eParameterDescriptorStatus fParameterList_U16_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_U16_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                INT16_T                                   │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_I16_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_I16_Read(uint16_t index, int16_t * pOutValue);
eParameterDescriptorStatus fParameterList_I16_ReadAndGetTimestampUs(uint16_t index, int16_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I16_ReadIfChanged(uint16_t index, int16_t * pReferenceValue, int16_t * pOutValue);
eParameterDescriptorStatus fParameterList_I16_ReadIfChangedAndGetTimestampUs(uint16_t index, int16_t * pReferenceValue, int16_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewerThanTimestampUs(uint16_t index, int16_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int16_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I16_ReadIfIsUpdatedWithinUs(uint16_t index, int16_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_I16_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int16_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewForId(uint16_t index, int16_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int16_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I16_Write(uint16_t index, int16_t value);
eParameterDescriptorStatus fParameterList_I16_WriteWithTimestampUs(uint16_t index, int16_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I16_WriteIfChanged(uint16_t index, int16_t value);
eParameterDescriptorStatus fParameterList_I16_WriteIfChangedWithTimestampUs(uint16_t index, int16_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I16_WriteAndNotify(uint16_t index, int16_t value);
eParameterDescriptorStatus fParameterList_I16_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_I16_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                UINT32_T                                  │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_U32_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_U32_Read(uint16_t index, uint32_t * pOutValue);
eParameterDescriptorStatus fParameterList_U32_ReadAndGetTimestampUs(uint16_t index, uint32_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U32_ReadIfChanged(uint16_t index, uint32_t * pReferenceValue, uint32_t * pOutValue);
eParameterDescriptorStatus fParameterList_U32_ReadIfChangedAndGetTimestampUs(uint16_t index, uint32_t * pReferenceValue, uint32_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewerThanTimestampUs(uint16_t index, uint32_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint32_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U32_ReadIfIsUpdatedWithinUs(uint16_t index, uint32_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_U32_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint32_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewForId(uint16_t index, uint32_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint32_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U32_Write(uint16_t index, uint32_t value);
eParameterDescriptorStatus fParameterList_U32_WriteWithTimestampUs(uint16_t index, uint32_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U32_WriteIfChanged(uint16_t index, uint32_t value);
eParameterDescriptorStatus fParameterList_U32_WriteIfChangedWithTimestampUs(uint16_t index, uint32_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U32_WriteAndNotify(uint16_t index, uint32_t value);
eParameterDescriptorStatus fParameterList_U32_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_U32_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                INT32_T                                   │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_I32_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_I32_Read(uint16_t index, int32_t * pOutValue);
eParameterDescriptorStatus fParameterList_I32_ReadAndGetTimestampUs(uint16_t index, int32_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I32_ReadIfChanged(uint16_t index, int32_t * pReferenceValue, int32_t * pOutValue);
eParameterDescriptorStatus fParameterList_I32_ReadIfChangedAndGetTimestampUs(uint16_t index, int32_t * pReferenceValue, int32_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewerThanTimestampUs(uint16_t index, int32_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int32_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I32_ReadIfIsUpdatedWithinUs(uint16_t index, int32_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_I32_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int32_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewForId(uint16_t index, int32_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int32_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I32_Write(uint16_t index, int32_t value);
eParameterDescriptorStatus fParameterList_I32_WriteWithTimestampUs(uint16_t index, int32_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I32_WriteIfChanged(uint16_t index, int32_t value);
eParameterDescriptorStatus fParameterList_I32_WriteIfChangedWithTimestampUs(uint16_t index, int32_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I32_WriteAndNotify(uint16_t index, int32_t value);
eParameterDescriptorStatus fParameterList_I32_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_I32_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                UINT64_T                                  │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_U64_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_U64_Read(uint16_t index, uint64_t * pOutValue);
eParameterDescriptorStatus fParameterList_U64_ReadAndGetTimestampUs(uint16_t index, uint64_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U64_ReadIfChanged(uint16_t index, uint64_t * pReferenceValue, uint64_t * pOutValue);
eParameterDescriptorStatus fParameterList_U64_ReadIfChangedAndGetTimestampUs(uint16_t index, uint64_t * pReferenceValue, uint64_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewerThanTimestampUs(uint16_t index, uint64_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint64_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U64_ReadIfIsUpdatedWithinUs(uint16_t index, uint64_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_U64_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint64_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewForId(uint16_t index, uint64_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint64_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_U64_Write(uint16_t index, uint64_t value);
eParameterDescriptorStatus fParameterList_U64_WriteWithTimestampUs(uint16_t index, uint64_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U64_WriteIfChanged(uint16_t index, uint64_t value);
eParameterDescriptorStatus fParameterList_U64_WriteIfChangedWithTimestampUs(uint16_t index, uint64_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_U64_WriteAndNotify(uint16_t index, uint64_t value);
eParameterDescriptorStatus fParameterList_U64_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_U64_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                                INT64_T                                   │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_I64_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_I64_Read(uint16_t index, int64_t * pOutValue);
eParameterDescriptorStatus fParameterList_I64_ReadAndGetTimestampUs(uint16_t index, int64_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I64_ReadIfChanged(uint16_t index, int64_t * pReferenceValue, int64_t * pOutValue);
eParameterDescriptorStatus fParameterList_I64_ReadIfChangedAndGetTimestampUs(uint16_t index, int64_t * pReferenceValue, int64_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewerThanTimestampUs(uint16_t index, int64_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int64_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I64_ReadIfIsUpdatedWithinUs(uint16_t index, int64_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_I64_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int64_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewForId(uint16_t index, int64_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int64_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_I64_Write(uint16_t index, int64_t value);
eParameterDescriptorStatus fParameterList_I64_WriteWithTimestampUs(uint16_t index, int64_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I64_WriteIfChanged(uint16_t index, int64_t value);
eParameterDescriptorStatus fParameterList_I64_WriteIfChangedWithTimestampUs(uint16_t index, int64_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_I64_WriteAndNotify(uint16_t index, int64_t value);
eParameterDescriptorStatus fParameterList_I64_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_I64_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                               FLOAT32_T                                  │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_F32_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_F32_Read(uint16_t index, float32_t * pOutValue);
eParameterDescriptorStatus fParameterList_F32_ReadAndGetTimestampUs(uint16_t index, float32_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F32_ReadIfChanged(uint16_t index, float32_t * pReferenceValue, float32_t * pOutValue);
eParameterDescriptorStatus fParameterList_F32_ReadIfChangedAndGetTimestampUs(uint16_t index, float32_t * pReferenceValue, float32_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewerThanTimestampUs(uint16_t index, float32_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, float32_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F32_ReadIfIsUpdatedWithinUs(uint16_t index, float32_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_F32_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, float32_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewForId(uint16_t index, float32_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, float32_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F32_Write(uint16_t index, float32_t value);
eParameterDescriptorStatus fParameterList_F32_WriteWithTimestampUs(uint16_t index, float32_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_F32_WriteIfChanged(uint16_t index, float32_t value);
eParameterDescriptorStatus fParameterList_F32_WriteIfChangedWithTimestampUs(uint16_t index, float32_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_F32_WriteAndNotify(uint16_t index, float32_t value);
eParameterDescriptorStatus fParameterList_F32_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_F32_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/*
* ┌──────────────────────────────────────────────────────────────────────────┐
* │                               FLOAT64_T                                  │
* └──────────────────────────────────────────────────────────────────────────┘
*/
eParameterDescriptorStatus fParameterList_F64_Reset(uint16_t index);
eParameterDescriptorStatus fParameterList_F64_Read(uint16_t index, float64_t * pOutValue);
eParameterDescriptorStatus fParameterList_F64_ReadAndGetTimestampUs(uint16_t index, float64_t * pOutValue,  uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F64_ReadIfChanged(uint16_t index, float64_t * pReferenceValue, float64_t * pOutValue);
eParameterDescriptorStatus fParameterList_F64_ReadIfChangedAndGetTimestampUs(uint16_t index, float64_t * pReferenceValue, float64_t * pOutValue, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewerThanTimestampUs(uint16_t index, float64_t * pOutValue, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, float64_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F64_ReadIfIsUpdatedWithinUs(uint16_t index, float64_t * pOutValue, uint64_t durationUs);
eParameterDescriptorStatus fParameterList_F64_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, float64_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewForId(uint16_t index, float64_t * pOutValue, eParameterDescriptorUserId userId);
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, float64_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs);
eParameterDescriptorStatus fParameterList_F64_Write(uint16_t index, float64_t value);
eParameterDescriptorStatus fParameterList_F64_WriteWithTimestampUs(uint16_t index, float64_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_F64_WriteIfChanged(uint16_t index, float64_t value);
eParameterDescriptorStatus fParameterList_F64_WriteIfChangedWithTimestampUs(uint16_t index, float64_t value, uint64_t timestampUs);
eParameterDescriptorStatus fParameterList_F64_WriteAndNotify(uint16_t index, float64_t value);
eParameterDescriptorStatus fParameterList_F64_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten);
eParameterDescriptorStatus fParameterList_F64_GetTimestamp(uint16_t index, uint64_t * pOutTsUs);

/* Exported variables ------------------------------------------------------- */

#ifdef __cplusplus
}
#endif

#endif /* PARAMETER_DESCRIPTOR_H */

/* === Copyright (c) 2026 FAS === EOF === */
