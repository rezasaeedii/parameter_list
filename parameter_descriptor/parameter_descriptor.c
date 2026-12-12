/**
  ******************************************************************************
  * @file    parameter_descriptor.c
  * @brief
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
  @verbatim

  @endverbatim
  */

/* Includes ----------------------------------------------------------------- */
#include "parameter_descriptor.h"
#include "smart_data.h"

/* Private defines ---------------------------------------------------------- */
/* Private macros ----------------------------------------------------------- */
/**
 * @brief Finds the smart data object of the parameter at an index of the
 *        parameter list, and checks that it is of the expected type.
 *
 * @param index_ Index of the parameter in the parameter list.
 * @param type_ Type the smart data object has to be.
 * @param pDesc_ Pointer to the parameter descriptor in the parameter list.
 * @return ePARAMETER_DESCRIPTOR_ERROR_INDEX for an unknown index,
 *         ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE for a missing smart data
 *         object, or ePARAMETER_DESCRIPTOR_ERROR_TYPE for a different type.
 */
#define GET_BY_INDEX_(index_, type_, pDesc_)                                            \
    do {                                                                                \
        (pDesc_) = (sParameterDescriptor *)fParameterList_GetByIndex(index_);           \
        if ((pDesc_) == NULL) {                                                         \
            return ePARAMETER_DESCRIPTOR_ERROR_INDEX;                                   \
        }                                                                               \
        if ((pDesc_)->pSmartData == NULL) {                                             \
            return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;                          \
        }                                                                               \
        if (((const sSmartDataCore *)(pDesc_)->pSmartData)->TypeInfo.Type != (type_)) { \
            return ePARAMETER_DESCRIPTOR_ERROR_TYPE;                                    \
        }                                                                               \
    } while (0)

/* Private types ------------------------------------------------------------ */
/* Private variables -------------------------------------------------------- */
/* Private function prototypes --------------------------------------------- */
/* Private functions -------------------------------------------------------- */
/* Exported variables ------------------------------------------------------- */

/*
  ==============================================================================
                        ##### Exported Functions #####
  ==============================================================================
*/


/**
 * @brief Receives an accepted write from a typed fParameterList_*_WriteAndNotify().
 *
 * @note Don't put your code in the function's body. Copy this function without PARAMETER_LIST_WEAK specifier and implement your own
 * logic in the application.
 *
 * @param sender
 * @param pEv
 * @return PARAMETER_LIST_WEAK
 */
PARAMETER_LIST_WEAK void fParameterDescriptor_ParameterWriteCompletedCallback(void* sender, void *pEvArgs) {

  PARAMETER_LIST_UNUSED_(sender);
  PARAMETER_LIST_UNUSED_(pEvArgs);
}

/**
 * @brief Receives an accepted write from a typed fParameterList_*_Write() if the parameter has reset proof tag.
 *
 * @note Don't put your code in the function's body. Copy this function without PARAMETER_LIST_WEAK specifier and implement your own
 * logic in the application.
 *
 * @param sender
 * @param pEv
 * @return PARAMETER_LIST_WEAK
 */
PARAMETER_LIST_WEAK void fParameterDescriptor_ParameterResetProofWriteCompletedCallback(void* sender, void *pEvArgs) {

    PARAMETER_LIST_UNUSED_(sender);
    PARAMETER_LIST_UNUSED_(pEvArgs);
}

/**
 * @brief Receives an accepted write from a typed fParameterList_*_Write() if the parameter is of SETTING type.
 *
 * @note Don't put your code in the function's body. Copy this function without PARAMETER_LIST_WEAK specifier and implement your own
 * logic in the application.
 *
 * @param sender
 * @param pEv
 * @return PARAMETER_LIST_WEAK
 */
PARAMETER_LIST_WEAK void fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback(void* sender, void *pEvArgs) {

    PARAMETER_LIST_UNUSED_(sender);
    PARAMETER_LIST_UNUSED_(pEvArgs);
}

/**
 * @brief Returns the descriptor of the parameter at an index of the parameter
 *        list; NULL when the index is out of range.
 *
 * It is defined by the generated parameter list, which is built together with
 * this library. The typed read, write and reset functions use it to find a
 * smart data object.
 */
PARAMETER_LIST_WEAK const sParameterDescriptor *fParameterList_GetByIndex(uint16_t index) {

    PARAMETER_LIST_UNUSED_(index);
    return NULL;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                BOOLEAN                                   │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_B8_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if (fSmartData_B8_Reset((sSmartDataB8 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_Read(uint16_t index, bool_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_Read((sSmartDataB8*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadAndGetTimestampUs(uint16_t index, bool_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadAndGetTimestampUs((sSmartDataB8*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfChanged(uint16_t index, bool_t * pReferenceValue, bool_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfChanged((sSmartDataB8*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfChangedAndGetTimestampUs(uint16_t index, bool_t * pReferenceValue, bool_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfChangedAndGetTimestampUs((sSmartDataB8*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewerThanTimestampUs(uint16_t index, bool_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfIsNewerThanTimestampUs((sSmartDataB8*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, bool_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataB8*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfIsUpdatedWithinUs(uint16_t index, bool_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfIsUpdatedWithinUs((sSmartDataB8*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, bool_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataB8*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewForId(uint16_t index, bool_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfIsNewForId((sSmartDataB8*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eParameterDescriptorStatus fParameterList_B8_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, bool_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_ReadIfIsNewForIdAndGetTimestamp((sSmartDataB8*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type B8.
 */
eParameterDescriptorStatus fParameterList_B8_Write(uint16_t index, bool_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_Write((sSmartDataB8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type B8.
 */
eParameterDescriptorStatus fParameterList_B8_WriteWithTimestampUs(uint16_t index, bool_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_WriteWithTimestampUs((sSmartDataB8*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type B8.
 */
eParameterDescriptorStatus fParameterList_B8_WriteIfChanged(uint16_t index, bool_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_WriteIfChanged((sSmartDataB8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type B8.
 */
eParameterDescriptorStatus fParameterList_B8_WriteIfChangedWithTimestampUs(uint16_t index, bool_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_WriteIfChangedWithTimestampUs((sSmartDataB8*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type B8.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_B8_WriteAndNotify(uint16_t index, bool_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_Write((sSmartDataB8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type B8.
 */
eParameterDescriptorStatus fParameterList_B8_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_B8_HasBeenWrittenSoFar((sSmartDataB8*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type B8.
 */
eParameterDescriptorStatus fParameterList_B8_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pDesc);

    if(fSmartData_B8_GetTimestamp((sSmartDataB8*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                UINT8_T                                   │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_U8_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if (fSmartData_U8_Reset((sSmartDataU8 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_Read(uint16_t index, uint8_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_Read((sSmartDataU8*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadAndGetTimestampUs(uint16_t index, uint8_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadAndGetTimestampUs((sSmartDataU8*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfChanged(uint16_t index, uint8_t * pReferenceValue, uint8_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfChanged((sSmartDataU8*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfChangedAndGetTimestampUs(uint16_t index, uint8_t * pReferenceValue, uint8_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfChangedAndGetTimestampUs((sSmartDataU8*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewerThanTimestampUs(uint16_t index, uint8_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfIsNewerThanTimestampUs((sSmartDataU8*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint8_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataU8*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfIsUpdatedWithinUs(uint16_t index, uint8_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfIsUpdatedWithinUs((sSmartDataU8*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint8_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataU8*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewForId(uint16_t index, uint8_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfIsNewForId((sSmartDataU8*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eParameterDescriptorStatus fParameterList_U8_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint8_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_ReadIfIsNewForIdAndGetTimestamp((sSmartDataU8*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;

}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U8.
 */
eParameterDescriptorStatus fParameterList_U8_Write(uint16_t index, uint8_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_Write((sSmartDataU8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U8.
 */
eParameterDescriptorStatus fParameterList_U8_WriteWithTimestampUs(uint16_t index, uint8_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_WriteWithTimestampUs((sSmartDataU8*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U8.
 */
eParameterDescriptorStatus fParameterList_U8_WriteIfChanged(uint16_t index, uint8_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_WriteIfChanged((sSmartDataU8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U8.
 */
eParameterDescriptorStatus fParameterList_U8_WriteIfChangedWithTimestampUs(uint16_t index, uint8_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_WriteIfChangedWithTimestampUs((sSmartDataU8*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U8.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_U8_WriteAndNotify(uint16_t index, uint8_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_Write((sSmartDataU8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U8.
 */
eParameterDescriptorStatus fParameterList_U8_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_U8_HasBeenWrittenSoFar((sSmartDataU8*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U8.
 */
eParameterDescriptorStatus fParameterList_U8_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pDesc);

    if(fSmartData_U8_GetTimestamp((sSmartDataU8*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                 INT8_T                                   │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_I8_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if (fSmartData_I8_Reset((sSmartDataI8 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_Read(uint16_t index, int8_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_Read((sSmartDataI8*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadAndGetTimestampUs(uint16_t index, int8_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadAndGetTimestampUs((sSmartDataI8*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfChanged(uint16_t index, int8_t * pReferenceValue, int8_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfChanged((sSmartDataI8*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfChangedAndGetTimestampUs(uint16_t index, int8_t * pReferenceValue, int8_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfChangedAndGetTimestampUs((sSmartDataI8*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewerThanTimestampUs(uint16_t index, int8_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfIsNewerThanTimestampUs((sSmartDataI8*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int8_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataI8*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfIsUpdatedWithinUs(uint16_t index, int8_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfIsUpdatedWithinUs((sSmartDataI8*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int8_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataI8*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewForId(uint16_t index, int8_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfIsNewForId((sSmartDataI8*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eParameterDescriptorStatus fParameterList_I8_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int8_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_ReadIfIsNewForIdAndGetTimestamp((sSmartDataI8*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I8.
 */
eParameterDescriptorStatus fParameterList_I8_Write(uint16_t index, int8_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_Write((sSmartDataI8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I8.
 */
eParameterDescriptorStatus fParameterList_I8_WriteWithTimestampUs(uint16_t index, int8_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_WriteWithTimestampUs((sSmartDataI8*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I8.
 */
eParameterDescriptorStatus fParameterList_I8_WriteIfChanged(uint16_t index, int8_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_WriteIfChanged((sSmartDataI8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I8.
 */
eParameterDescriptorStatus fParameterList_I8_WriteIfChangedWithTimestampUs(uint16_t index, int8_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_WriteIfChangedWithTimestampUs((sSmartDataI8*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I8.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_I8_WriteAndNotify(uint16_t index, int8_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_Write((sSmartDataI8*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I8.
 */
eParameterDescriptorStatus fParameterList_I8_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_I8_HasBeenWrittenSoFar((sSmartDataI8*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I8.
 */
eParameterDescriptorStatus fParameterList_I8_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pDesc);

    if(fSmartData_I8_GetTimestamp((sSmartDataI8*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                UINT16_T                                  │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_U16_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if (fSmartData_U16_Reset((sSmartDataU16 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_Read(uint16_t index, uint16_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_Read((sSmartDataU16*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadAndGetTimestampUs(uint16_t index, uint16_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadAndGetTimestampUs((sSmartDataU16*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfChanged(uint16_t index, uint16_t * pReferenceValue, uint16_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfChanged((sSmartDataU16*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfChangedAndGetTimestampUs(uint16_t index, uint16_t * pReferenceValue, uint16_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfChangedAndGetTimestampUs((sSmartDataU16*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewerThanTimestampUs(uint16_t index, uint16_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfIsNewerThanTimestampUs((sSmartDataU16*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint16_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataU16*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfIsUpdatedWithinUs(uint16_t index, uint16_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfIsUpdatedWithinUs((sSmartDataU16*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint16_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataU16*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewForId(uint16_t index, uint16_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfIsNewForId((sSmartDataU16*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eParameterDescriptorStatus fParameterList_U16_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint16_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_ReadIfIsNewForIdAndGetTimestamp((sSmartDataU16*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U16.
 */
eParameterDescriptorStatus fParameterList_U16_Write(uint16_t index, uint16_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_Write((sSmartDataU16*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U16.
 */
eParameterDescriptorStatus fParameterList_U16_WriteWithTimestampUs(uint16_t index, uint16_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_WriteWithTimestampUs((sSmartDataU16*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U16.
 */
eParameterDescriptorStatus fParameterList_U16_WriteIfChanged(uint16_t index, uint16_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_WriteIfChanged((sSmartDataU16*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U16.
 */
eParameterDescriptorStatus fParameterList_U16_WriteIfChangedWithTimestampUs(uint16_t index, uint16_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_WriteIfChangedWithTimestampUs((sSmartDataU16*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U16.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_U16_WriteAndNotify(uint16_t index, uint16_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_Write((sSmartDataU16*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U16.
 */
eParameterDescriptorStatus fParameterList_U16_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_U16_HasBeenWrittenSoFar((sSmartDataU16*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U16.
 */
eParameterDescriptorStatus fParameterList_U16_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pDesc);

    if(fSmartData_U16_GetTimestamp((sSmartDataU16*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                INT16_T                                   │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_I16_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if (fSmartData_I16_Reset((sSmartDataI16 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_Read(uint16_t index, int16_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_Read((sSmartDataI16*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadAndGetTimestampUs(uint16_t index, int16_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadAndGetTimestampUs((sSmartDataI16*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfChanged(uint16_t index, int16_t * pReferenceValue, int16_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfChanged((sSmartDataI16*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfChangedAndGetTimestampUs(uint16_t index, int16_t * pReferenceValue, int16_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfChangedAndGetTimestampUs((sSmartDataI16*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewerThanTimestampUs(uint16_t index, int16_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfIsNewerThanTimestampUs((sSmartDataI16*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int16_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataI16*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfIsUpdatedWithinUs(uint16_t index, int16_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfIsUpdatedWithinUs((sSmartDataI16*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int16_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataI16*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewForId(uint16_t index, int16_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfIsNewForId((sSmartDataI16*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eParameterDescriptorStatus fParameterList_I16_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int16_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_ReadIfIsNewForIdAndGetTimestamp((sSmartDataI16*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I16.
 */
eParameterDescriptorStatus fParameterList_I16_Write(uint16_t index, int16_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_Write((sSmartDataI16*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I16.
 */
eParameterDescriptorStatus fParameterList_I16_WriteWithTimestampUs(uint16_t index, int16_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_WriteWithTimestampUs((sSmartDataI16*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I16.
 */
eParameterDescriptorStatus fParameterList_I16_WriteIfChanged(uint16_t index, int16_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_WriteIfChanged((sSmartDataI16*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I16.
 */
eParameterDescriptorStatus fParameterList_I16_WriteIfChangedWithTimestampUs(uint16_t index, int16_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_WriteIfChangedWithTimestampUs((sSmartDataI16*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I16.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_I16_WriteAndNotify(uint16_t index, int16_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_Write((sSmartDataI16*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I16.
 */
eParameterDescriptorStatus fParameterList_I16_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_I16_HasBeenWrittenSoFar((sSmartDataI16*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I16.
 */
eParameterDescriptorStatus fParameterList_I16_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pDesc);

    if(fSmartData_I16_GetTimestamp((sSmartDataI16*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                UINT32_T                                  │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_U32_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if (fSmartData_U32_Reset((sSmartDataU32 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_Read(uint16_t index, uint32_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_Read((sSmartDataU32*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadAndGetTimestampUs(uint16_t index, uint32_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadAndGetTimestampUs((sSmartDataU32*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfChanged(uint16_t index, uint32_t * pReferenceValue, uint32_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfChanged((sSmartDataU32*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfChangedAndGetTimestampUs(uint16_t index, uint32_t * pReferenceValue, uint32_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfChangedAndGetTimestampUs((sSmartDataU32*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewerThanTimestampUs(uint16_t index, uint32_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfIsNewerThanTimestampUs((sSmartDataU32*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint32_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataU32*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfIsUpdatedWithinUs(uint16_t index, uint32_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfIsUpdatedWithinUs((sSmartDataU32*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint32_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataU32*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewForId(uint16_t index, uint32_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfIsNewForId((sSmartDataU32*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eParameterDescriptorStatus fParameterList_U32_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint32_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_ReadIfIsNewForIdAndGetTimestamp((sSmartDataU32*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U32.
 */
eParameterDescriptorStatus fParameterList_U32_Write(uint16_t index, uint32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_Write((sSmartDataU32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U32.
 */
eParameterDescriptorStatus fParameterList_U32_WriteWithTimestampUs(uint16_t index, uint32_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_WriteWithTimestampUs((sSmartDataU32*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U32.
 */
eParameterDescriptorStatus fParameterList_U32_WriteIfChanged(uint16_t index, uint32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_WriteIfChanged((sSmartDataU32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U32.
 */
eParameterDescriptorStatus fParameterList_U32_WriteIfChangedWithTimestampUs(uint16_t index, uint32_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_WriteIfChangedWithTimestampUs((sSmartDataU32*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U32.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_U32_WriteAndNotify(uint16_t index, uint32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_Write((sSmartDataU32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U32.
 */
eParameterDescriptorStatus fParameterList_U32_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_U32_HasBeenWrittenSoFar((sSmartDataU32*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U32.
 */
eParameterDescriptorStatus fParameterList_U32_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pDesc);

    if(fSmartData_U32_GetTimestamp((sSmartDataU32*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                INT32_T                                   │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_I32_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if (fSmartData_I32_Reset((sSmartDataI32 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_Read(uint16_t index, int32_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_Read((sSmartDataI32*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadAndGetTimestampUs(uint16_t index, int32_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadAndGetTimestampUs((sSmartDataI32*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfChanged(uint16_t index, int32_t * pReferenceValue, int32_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfChanged((sSmartDataI32*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfChangedAndGetTimestampUs(uint16_t index, int32_t * pReferenceValue, int32_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfChangedAndGetTimestampUs((sSmartDataI32*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewerThanTimestampUs(uint16_t index, int32_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfIsNewerThanTimestampUs((sSmartDataI32*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int32_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataI32*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfIsUpdatedWithinUs(uint16_t index, int32_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfIsUpdatedWithinUs((sSmartDataI32*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int32_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataI32*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewForId(uint16_t index, int32_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfIsNewForId((sSmartDataI32*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eParameterDescriptorStatus fParameterList_I32_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int32_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_ReadIfIsNewForIdAndGetTimestamp((sSmartDataI32*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I32.
 */
eParameterDescriptorStatus fParameterList_I32_Write(uint16_t index, int32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_Write((sSmartDataI32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I32.
 */
eParameterDescriptorStatus fParameterList_I32_WriteWithTimestampUs(uint16_t index, int32_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_WriteWithTimestampUs((sSmartDataI32*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I32.
 */
eParameterDescriptorStatus fParameterList_I32_WriteIfChanged(uint16_t index, int32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_WriteIfChanged((sSmartDataI32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I32.
 */
eParameterDescriptorStatus fParameterList_I32_WriteIfChangedWithTimestampUs(uint16_t index, int32_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_WriteIfChangedWithTimestampUs((sSmartDataI32*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I32.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_I32_WriteAndNotify(uint16_t index, int32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_Write((sSmartDataI32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I32.
 */
eParameterDescriptorStatus fParameterList_I32_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_I32_HasBeenWrittenSoFar((sSmartDataI32*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I32.
 */
eParameterDescriptorStatus fParameterList_I32_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pDesc);

    if(fSmartData_I32_GetTimestamp((sSmartDataI32*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                UINT64_T                                  │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_U64_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if (fSmartData_U64_Reset((sSmartDataU64 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_Read(uint16_t index, uint64_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_Read((sSmartDataU64*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadAndGetTimestampUs(uint16_t index, uint64_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadAndGetTimestampUs((sSmartDataU64*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfChanged(uint16_t index, uint64_t * pReferenceValue, uint64_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfChanged((sSmartDataU64*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfChangedAndGetTimestampUs(uint16_t index, uint64_t * pReferenceValue, uint64_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfChangedAndGetTimestampUs((sSmartDataU64*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewerThanTimestampUs(uint16_t index, uint64_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfIsNewerThanTimestampUs((sSmartDataU64*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, uint64_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataU64*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfIsUpdatedWithinUs(uint16_t index, uint64_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfIsUpdatedWithinUs((sSmartDataU64*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, uint64_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataU64*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewForId(uint16_t index, uint64_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfIsNewForId((sSmartDataU64*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eParameterDescriptorStatus fParameterList_U64_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, uint64_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_ReadIfIsNewForIdAndGetTimestamp((sSmartDataU64*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U64.
 */
eParameterDescriptorStatus fParameterList_U64_Write(uint16_t index, uint64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_Write((sSmartDataU64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U64.
 */
eParameterDescriptorStatus fParameterList_U64_WriteWithTimestampUs(uint16_t index, uint64_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_WriteWithTimestampUs((sSmartDataU64*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U64.
 */
eParameterDescriptorStatus fParameterList_U64_WriteIfChanged(uint16_t index, uint64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_WriteIfChanged((sSmartDataU64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U64.
 */
eParameterDescriptorStatus fParameterList_U64_WriteIfChangedWithTimestampUs(uint16_t index, uint64_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_WriteIfChangedWithTimestampUs((sSmartDataU64*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U64.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_U64_WriteAndNotify(uint16_t index, uint64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_Write((sSmartDataU64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type U64.
 */
eParameterDescriptorStatus fParameterList_U64_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_U64_HasBeenWrittenSoFar((sSmartDataU64*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type U64.
 */
eParameterDescriptorStatus fParameterList_U64_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pDesc);

    if(fSmartData_U64_GetTimestamp((sSmartDataU64*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                                INT64_T                                   │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_I64_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if (fSmartData_I64_Reset((sSmartDataI64 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_Read(uint16_t index, int64_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_Read((sSmartDataI64*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadAndGetTimestampUs(uint16_t index, int64_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadAndGetTimestampUs((sSmartDataI64*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfChanged(uint16_t index, int64_t * pReferenceValue, int64_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfChanged((sSmartDataI64*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfChangedAndGetTimestampUs(uint16_t index, int64_t * pReferenceValue, int64_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfChangedAndGetTimestampUs((sSmartDataI64*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewerThanTimestampUs(uint16_t index, int64_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfIsNewerThanTimestampUs((sSmartDataI64*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, int64_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataI64*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfIsUpdatedWithinUs(uint16_t index, int64_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfIsUpdatedWithinUs((sSmartDataI64*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, int64_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataI64*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewForId(uint16_t index, int64_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfIsNewForId((sSmartDataI64*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eParameterDescriptorStatus fParameterList_I64_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, int64_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_ReadIfIsNewForIdAndGetTimestamp((sSmartDataI64*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I64.
 */
eParameterDescriptorStatus fParameterList_I64_Write(uint16_t index, int64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_Write((sSmartDataI64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I64.
 */
eParameterDescriptorStatus fParameterList_I64_WriteWithTimestampUs(uint16_t index, int64_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_WriteWithTimestampUs((sSmartDataI64*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I64.
 */
eParameterDescriptorStatus fParameterList_I64_WriteIfChanged(uint16_t index, int64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_WriteIfChanged((sSmartDataI64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I64.
 */
eParameterDescriptorStatus fParameterList_I64_WriteIfChangedWithTimestampUs(uint16_t index, int64_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_WriteIfChangedWithTimestampUs((sSmartDataI64*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I64.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_I64_WriteAndNotify(uint16_t index, int64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_Write((sSmartDataI64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type I64.
 */
eParameterDescriptorStatus fParameterList_I64_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_I64_HasBeenWrittenSoFar((sSmartDataI64*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type I64.
 */
eParameterDescriptorStatus fParameterList_I64_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pDesc);

    if(fSmartData_I64_GetTimestamp((sSmartDataI64*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                               FLOAT32_T                                  │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

eParameterDescriptorStatus fParameterList_F32_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if (fSmartData_F32_Reset((sSmartDataF32 *)pDesc->pSmartData) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_Read(uint16_t index, float32_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_Read((sSmartDataF32*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadAndGetTimestampUs(uint16_t index, float32_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadAndGetTimestampUs((sSmartDataF32*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfChanged(uint16_t index, float32_t * pReferenceValue, float32_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfChanged((sSmartDataF32*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfChangedAndGetTimestampUs(uint16_t index, float32_t * pReferenceValue, float32_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfChangedAndGetTimestampUs((sSmartDataF32*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewerThanTimestampUs(uint16_t index, float32_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfIsNewerThanTimestampUs((sSmartDataF32*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, float32_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataF32*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfIsUpdatedWithinUs(uint16_t index, float32_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfIsUpdatedWithinUs((sSmartDataF32*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, float32_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataF32*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewForId(uint16_t index, float32_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfIsNewForId((sSmartDataF32*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eParameterDescriptorStatus fParameterList_F32_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, float32_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_ReadIfIsNewForIdAndGetTimestamp((sSmartDataF32*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F32.
 */
eParameterDescriptorStatus fParameterList_F32_Write(uint16_t index, float32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_Write((sSmartDataF32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F32.
 */
eParameterDescriptorStatus fParameterList_F32_WriteWithTimestampUs(uint16_t index, float32_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_WriteWithTimestampUs((sSmartDataF32*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F32.
 */
eParameterDescriptorStatus fParameterList_F32_WriteIfChanged(uint16_t index, float32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_WriteIfChanged((sSmartDataF32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F32.
 */
eParameterDescriptorStatus fParameterList_F32_WriteIfChangedWithTimestampUs(uint16_t index, float32_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_WriteIfChangedWithTimestampUs((sSmartDataF32*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type F32.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_F32_WriteAndNotify(uint16_t index, float32_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_Write((sSmartDataF32*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type F32.
 */
eParameterDescriptorStatus fParameterList_F32_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_F32_HasBeenWrittenSoFar((sSmartDataF32*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F32.
 */
eParameterDescriptorStatus fParameterList_F32_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pDesc);

    if(fSmartData_F32_GetTimestamp((sSmartDataF32*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
 * ┌──────────────────────────────────────────────────────────────────────────┐
 * │                               FLOAT64_T                                  │
 * └──────────────────────────────────────────────────────────────────────────┘
 */

/**
* @brief Resets the smart data of the parameter at the given index in the
*        parameter list to its default state.
*
* @param index Index of the parameter in the parameter list.
* @return eParameterDescriptorStatus Status of the reset operation;
*         ePARAMETER_DESCRIPTOR_ERROR_TYPE if that parameter is not
*         a float64_t.
*/
eParameterDescriptorStatus fParameterList_F64_Reset(uint16_t index) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_Reset((sSmartDataF64*)(pDesc->pSmartData)) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_Read(uint16_t index, float64_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_Read((sSmartDataF64*)(pDesc->pSmartData), pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the current value and its timestamp from the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadAndGetTimestampUs(uint16_t index, float64_t * pOutValue,  uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadAndGetTimestampUs((sSmartDataF64*)(pDesc->pSmartData), pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data of the parameter at the given index in the
 *        parameter list, but only if the parameter's value differs from
 *        the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfChanged(uint16_t index, float64_t * pReferenceValue, float64_t * pOutValue) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfChanged((sSmartDataF64*)(pDesc->pSmartData), pReferenceValue, pOutValue) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and the associated timestamp for the
 *        parameter at the given index in the parameter list, but only
 *        if the parameter's value differs from the reference value.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfChangedAndGetTimestampUs(uint16_t index, float64_t * pReferenceValue, float64_t * pOutValue, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfChangedAndGetTimestampUs((sSmartDataF64*)(pDesc->pSmartData), pReferenceValue, pOutValue, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}


/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if its timestamp is newer than
 *        the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewerThanTimestampUs(uint16_t index, float64_t * pOutValue, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfIsNewerThanTimestampUs((sSmartDataF64*)(pDesc->pSmartData), pOutValue, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data and its timestamp for the parameter at the
 *        given index in the parameter list, but only if its timestamp
 *        is newer than the specified timestamp.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param timestampUs Reference timestamp in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs(uint16_t index, float64_t * pOutValue, uint64_t timestampUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfIsNewerThanTimestampUsAndGetTimestampUs((sSmartDataF64*)(pDesc->pSmartData), pOutValue, timestampUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if it has been updated within
 *        the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfIsUpdatedWithinUs(uint16_t index, float64_t * pOutValue, uint64_t durationUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfIsUpdatedWithinUs((sSmartDataF64*)(pDesc->pSmartData), pOutValue, durationUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if the data has been updated
 *        within the specified duration.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param durationUs Maximum allowed time since the last update, in microseconds.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfIsUpdatedWithinUsAndGetTimestampUs(uint16_t index, float64_t * pOutValue, uint64_t durationUs, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfIsUpdatedWithinUsAndGetTimestampUs((sSmartDataF64*)(pDesc->pSmartData), pOutValue, durationUs, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data is available for
 *        the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewForId(uint16_t index, float64_t * pOutValue, eParameterDescriptorUserId userId) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfIsNewForId((sSmartDataF64*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Reads the smart data for the parameter at the given index in
 *        the parameter list, but only if new data has been received
 *        for the specified user.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @param userId Identifier of the user requesting the data.
 * @param pOutTimestampUs Pointer to the output timestamp in microseconds.
 * @return eParameterDescriptorStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eParameterDescriptorStatus fParameterList_F64_ReadIfIsNewForIdAndGetTimestamp(uint16_t index, float64_t * pOutValue, eParameterDescriptorUserId userId, uint64_t *pOutTimestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_ReadIfIsNewForIdAndGetTimestamp((sSmartDataF64*)(pDesc->pSmartData), pOutValue, (eSmartDataUserId)userId, pOutTimestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;

}


/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F64.
 */
eParameterDescriptorStatus fParameterList_F64_Write(uint16_t index, float64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_Write((sSmartDataF64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F64.
 */
eParameterDescriptorStatus fParameterList_F64_WriteWithTimestampUs(uint16_t index, float64_t value,  uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_WriteWithTimestampUs((sSmartDataF64*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;

}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list, only if the new value differs from
 *        the current one.
 *
 * @param index  Index of the parameter in the parameter list.
 * @param value  The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F64.
 */
eParameterDescriptorStatus fParameterList_F64_WriteIfChanged(uint16_t index, float64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_WriteIfChanged((sSmartDataF64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value with the specified timestamp to the smart data
 *        of the parameter at the given index in the parameter list, only
 *        if the new value differs from the current one.
 *
 * @param index       Index of the parameter in the parameter list.
 * @param value       The value to be written.
 * @param timestampUs Timestamp associated with the value, in microseconds.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F64.
 */
eParameterDescriptorStatus fParameterList_F64_WriteIfChangedWithTimestampUs(uint16_t index, float64_t value, uint64_t timestampUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_WriteIfChangedWithTimestampUs((sSmartDataF64*)(pDesc->pSmartData), &value, timestampUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Writes a value to the smart data of the parameter at the given
 *        index in the parameter list and raises a parameter-write-completed
 *        event.
 *
 * @param index Index of the parameter in the parameter list.
 * @param value The value to be written.
 * @return eParameterDescriptorStatus Status of the write operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type F64.
 *
 * @note The event is raised only if the write is accepted by the
 *       underlying smart data.
 */
eParameterDescriptorStatus fParameterList_F64_WriteAndNotify(uint16_t index, float64_t value) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_Write((sSmartDataF64*)(pDesc->pSmartData), &value) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
    }

    if(pDesc->TagResetProof != 0) {
        fParameterDescriptor_ParameterResetProofWriteCompletedCallback((void*)pDesc, NULL);
    }

    if(pDesc->Type == ePARAMETER_TYPE_SETTING) {
        fParameterDescriptor_ParameterTypeSettingWriteCompletedCallback((void*)pDesc, NULL);
    }

    fParameterDescriptor_ParameterWriteCompletedCallback((void*)pDesc, NULL);

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Checks whether the smart data of the parameter at the given
 *        index in the parameter list has been written at least once.
 *
 * @param index           Index of the parameter in the parameter list.
 * @param pOutHasBeenWritten Pointer to the output value; set to TRUE if the
 *                        smart data has been written at least once,
 *                        otherwise FALSE.
 * @return eParameterDescriptorStatus Status of the operation;
 *         ePARAMETER_DESCRIPTOR_ERROR_DATA_TYPE_NOT_SUPPORTED if the
 *         parameter is not of type F64.
 */
eParameterDescriptorStatus fParameterList_F64_HasBeenWrittenSoFar(uint16_t index, bool_t *pOutHasBeenWritten) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if (pOutHasBeenWritten == NULL) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    *pOutHasBeenWritten = fSmartData_F64_HasBeenWrittenSoFar((sSmartDataF64*)(pDesc->pSmartData));

    return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Gets the timestamp of the smart data of the parameter at the
 *        given index in the parameter list.
 *
 * @param index    Index of the parameter in the parameter list.
 * @param pOutTsUs Pointer to the output timestamp, in microseconds.
 * @return eParameterDescriptorStatus Status of the operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if the parameter is
 *         not of type F64.
 */
eParameterDescriptorStatus fParameterList_F64_GetTimestamp(uint16_t index, uint64_t * pOutTsUs) {

    sParameterDescriptor *pDesc = NULL;
    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pDesc);

    if(fSmartData_F64_GetTimestamp((sSmartDataF64*)(pDesc->pSmartData), pOutTsUs) != eSMART_DATA_OK) {
        return ePARAMETER_DESCRIPTOR_ERROR_READ;
    }

    return ePARAMETER_DESCRIPTOR_OK;
}

/*
  ==============================================================================
                        ##### Private Functions #####
  ==============================================================================
*/

/* === Copyright (c) 2026 FAS === EOF === */
