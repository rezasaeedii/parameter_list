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

/* Private defines ---------------------------------------------------------- */
/* Private macros ----------------------------------------------------------- */
/**
 * @brief Finds the smart data object of the parameter at an index of the
 *        parameter list, and checks that it is of the expected type.
 *
 * @param index_ Index of the parameter in the parameter list.
 * @param type_ Type the smart data object has to be.
 * @param pSd_ Pointer the smart data object is put in.
 * @return eSMART_DATA_ERROR_NULL_POINTER if there is no parameter at the index,
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if its smart data object is
 *         of another type.
 */
#define GET_BY_INDEX_(index_, type_, pSd_)                                                              \
    do {                                                                                                \
        const sParameterDescriptor *pDescriptor_ = fParameterList_GetByIndex(index_);                   \
        if (pDescriptor_ == NULL) {                                                                     \
            return eSMART_DATA_ERROR_NULL_POINTER;                                                      \
        }                                                                                               \
        if (((const sSmartDataCore *)pDescriptor_->pSmartData)->TypeInfo.Type != (type_)) {             \
            return eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED;                                           \
        }                                                                                               \
        (pSd_) = pDescriptor_->pSmartData;                                                              \
    } while (0)
/* Private types ------------------------------------------------------------ */
/* Private variables -------------------------------------------------------- */
/* Private function prototypes --------------------------------------------- */
/**
 * @brief Returns the descriptor of the parameter at an index of the parameter
 *        list; NULL when the index is out of range.
 *
 * It is defined by the generated parameter list, which is built together with
 * this library; the fParameterList_..._ReadByIndex / _WriteByIndex functions
 * use it to find a smart data object.
 */
const sParameterDescriptor *fParameterList_GetByIndex(uint16_t index);
/* Private functions -------------------------------------------------------- */
/* Exported variables ------------------------------------------------------- */

/*
  ==============================================================================
                        ##### Exported Functions #####
  ==============================================================================
*/
/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteB8(const sParameterDescriptor * pParamDesc, bool_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataB8 *pSd = (sSmartDataB8*)(pParamDesc->pSmartData);
  if(fSmartData_B8_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteU8(const sParameterDescriptor * pParamDesc, uint8_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataU8 *pSd = (sSmartDataU8*)(pParamDesc->pSmartData);
  if(fSmartData_U8_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteI8(const sParameterDescriptor * pParamDesc, int8_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataI8 *pSd = (sSmartDataI8*)(pParamDesc->pSmartData);
  if(fSmartData_I8_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }
 
  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteU16(const sParameterDescriptor * pParamDesc, uint16_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataU16 *pSd = (sSmartDataU16*)(pParamDesc->pSmartData);
  if(fSmartData_U16_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }
 
  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted. 
 */
eParameterDescriptorStatus fParameterDescriptor_WriteI16(const sParameterDescriptor * pParamDesc, int16_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataI16 *pSd = (sSmartDataI16*)(pParamDesc->pSmartData);
  if(fSmartData_I16_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteU32(const sParameterDescriptor * pParamDesc, uint32_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataU32 *pSd = (sSmartDataU32*)(pParamDesc->pSmartData);
  if(fSmartData_U32_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteI32(const sParameterDescriptor * pParamDesc, int32_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataI32 *pSd = (sSmartDataI32*)(pParamDesc->pSmartData);
  if(fSmartData_I32_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteU64(const sParameterDescriptor * pParamDesc, uint64_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataU64 *pSd = (sSmartDataU64*)(pParamDesc->pSmartData);
  if(fSmartData_U64_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteI64(const sParameterDescriptor * pParamDesc, int64_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataI64 *pSd = (sSmartDataI64*)(pParamDesc->pSmartData);
  if(fSmartData_I64_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteF32(const sParameterDescriptor * pParamDesc, float32_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataF32 *pSd = (sSmartDataF32*)(pParamDesc->pSmartData);
  if(fSmartData_F32_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief
 *
 * @param pParamDesc
 * @param value
 * @return eParameterDescriptorStatus
 *
 * @note The event says the value CHANGED, so it is raised only after a
 * write the smart data actually accepted.
 */
eParameterDescriptorStatus fParameterDescriptor_WriteF64(const sParameterDescriptor * pParamDesc, float64_t value) {

  if(pParamDesc == NULL) {
    return ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE;
  }

  sSmartDataF64 *pSd = (sSmartDataF64*)(pParamDesc->pSmartData);
  if(fSmartData_F64_Write(pSd, &value) != eSMART_DATA_OK) {
    return ePARAMETER_DESCRIPTOR_ERROR_WRITE;
  }

  fParameterDescriptor_ParameterWriteCompletedCallback(pParamDesc, NULL);

  return ePARAMETER_DESCRIPTOR_OK;
}

/**
 * @brief Raises the write event whenever a write to the parameter is accessed via fParameterDescriptor_WriteXX() functions.
 *
 * @note Don't put your code in the function's body. Copy this function without PARAMETER_LIST_WEAK specifier and implement your own
 * logic in the application.
 *
 * @param sender
 * @param pEv
 * @return PARAMETER_LIST_WEAK
 */
PARAMETER_LIST_WEAK void fParameterDescriptor_ParameterWriteCompletedCallback(const sParameterDescriptor *sender, void *pEv) {

  PARAMETER_LIST_UNUSED_(sender);
  PARAMETER_LIST_UNUSED_(pEv);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eSmartDataStatus fParameterList_B8_ReadByIndex(uint16_t index, bool_t * pOutValue) {

    sSmartDataB8 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pSd);

    return fSmartData_B8_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a bool_t.
 */
eSmartDataStatus fParameterList_B8_WriteByIndex(uint16_t index, bool_t *pValue) {

    sSmartDataB8 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_B8, pSd);

    return fSmartData_B8_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eSmartDataStatus fParameterList_U8_ReadByIndex(uint16_t index, uint8_t * pOutValue) {

    sSmartDataU8 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pSd);

    return fSmartData_U8_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint8_t.
 */
eSmartDataStatus fParameterList_U8_WriteByIndex(uint16_t index, uint8_t *pValue) {

    sSmartDataU8 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U8, pSd);

    return fSmartData_U8_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eSmartDataStatus fParameterList_I8_ReadByIndex(uint16_t index, int8_t * pOutValue) {

    sSmartDataI8 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pSd);

    return fSmartData_I8_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int8_t.
 */
eSmartDataStatus fParameterList_I8_WriteByIndex(uint16_t index, int8_t *pValue) {

    sSmartDataI8 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I8, pSd);

    return fSmartData_I8_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eSmartDataStatus fParameterList_U16_ReadByIndex(uint16_t index, uint16_t * pOutValue) {

    sSmartDataU16 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pSd);

    return fSmartData_U16_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint16_t.
 */
eSmartDataStatus fParameterList_U16_WriteByIndex(uint16_t index, uint16_t *pValue) {

    sSmartDataU16 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U16, pSd);

    return fSmartData_U16_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eSmartDataStatus fParameterList_I16_ReadByIndex(uint16_t index, int16_t * pOutValue) {

    sSmartDataI16 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pSd);

    return fSmartData_I16_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int16_t.
 */
eSmartDataStatus fParameterList_I16_WriteByIndex(uint16_t index, int16_t *pValue) {

    sSmartDataI16 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I16, pSd);

    return fSmartData_I16_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eSmartDataStatus fParameterList_U32_ReadByIndex(uint16_t index, uint32_t * pOutValue) {

    sSmartDataU32 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pSd);

    return fSmartData_U32_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint32_t.
 */
eSmartDataStatus fParameterList_U32_WriteByIndex(uint16_t index, uint32_t *pValue) {

    sSmartDataU32 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U32, pSd);

    return fSmartData_U32_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eSmartDataStatus fParameterList_I32_ReadByIndex(uint16_t index, int32_t * pOutValue) {

    sSmartDataI32 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pSd);

    return fSmartData_I32_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int32_t.
 */
eSmartDataStatus fParameterList_I32_WriteByIndex(uint16_t index, int32_t *pValue) {

    sSmartDataI32 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I32, pSd);

    return fSmartData_I32_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eSmartDataStatus fParameterList_U64_ReadByIndex(uint16_t index, uint64_t * pOutValue) {

    sSmartDataU64 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pSd);

    return fSmartData_U64_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a uint64_t.
 */
eSmartDataStatus fParameterList_U64_WriteByIndex(uint16_t index, uint64_t *pValue) {

    sSmartDataU64 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_U64, pSd);

    return fSmartData_U64_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eSmartDataStatus fParameterList_I64_ReadByIndex(uint16_t index, int64_t * pOutValue) {

    sSmartDataI64 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pSd);

    return fSmartData_I64_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a int64_t.
 */
eSmartDataStatus fParameterList_I64_WriteByIndex(uint16_t index, int64_t *pValue) {

    sSmartDataI64 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_I64, pSd);

    return fSmartData_I64_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eSmartDataStatus fParameterList_F32_ReadByIndex(uint16_t index, float32_t * pOutValue) {

    sSmartDataF32 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pSd);

    return fSmartData_F32_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float32_t.
 */
eSmartDataStatus fParameterList_F32_WriteByIndex(uint16_t index, float32_t *pValue) {

    sSmartDataF32 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F32, pSd);

    return fSmartData_F32_Write(pSd, pValue);
}

/**
 * @brief Reads the current value of the smart data of the parameter at an
 *        index of the parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pOutValue Pointer to the output value.
 * @return eSmartDataStatus Status of the read operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eSmartDataStatus fParameterList_F64_ReadByIndex(uint16_t index, float64_t * pOutValue) {

    sSmartDataF64 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pSd);

    return fSmartData_F64_Read(pSd, pOutValue);
}

/**
 * @brief Writes a value to the smart data of the parameter at an index of the
 *        parameter list.
 *
 * @param index Index of the parameter in the parameter list.
 * @param pValue Pointer to the value to be written.
 * @return eSmartDataStatus Status of the write operation;
 *         eSMART_DATA_ERROR_DATA_TYPE_NOT_SUPPORTED if that parameter is not
 *         a float64_t.
 */
eSmartDataStatus fParameterList_F64_WriteByIndex(uint16_t index, float64_t *pValue) {

    sSmartDataF64 *pSd = NULL;

    GET_BY_INDEX_(index, eSMART_DATA_TYPE_F64, pSd);

    return fSmartData_F64_Write(pSd, pValue);
}

/*
  ==============================================================================
                        ##### Private Functions #####
  ==============================================================================
*/

/* === Copyright (c) 2026 FAS === EOF === */
