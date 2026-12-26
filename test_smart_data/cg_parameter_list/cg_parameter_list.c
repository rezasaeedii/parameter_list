/**
  ******************************************************************************
  * @file    cg_parameter_list.c
  * @brief   Generated parameter list and its access functions.
  *
  * This file is generated automatically - DO NOT EDIT IT BY HAND.
  * Generator      : parameter_list_code_generator v1.05.00
  * Generated at   : 2026-12-26 21:54:18 +0330
  * Input file(s)  : parameter_lists/flight_parameters.xml
  * Parameters     : 22 value(s) in 1 structure(s)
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

/* Includes ----------------------------------------------------------------- */
#include "cg_parameter_list.h"

#include <stddef.h>
#include <string.h>

#include "smart_data.h"
#include "cg_smart_data.h"

/* Private defines ---------------------------------------------------------- */
/* Private macros ----------------------------------------------------------- */
/* Private types ------------------------------------------------------------ */
/* Private variables -------------------------------------------------------- */
/* Private functions -------------------------------------------------------- */
/* Exported variables ------------------------------------------------------- */
/**
 * @brief Descriptor of every parameter of the merged parameter list. The order of the entries matches the index macros of 'cg_parameter_list_defines.h'.
 *
 */
const sParameterDescriptor ParameterList[PARAMETER_LIST_QTY] = {
    /* [0] ENGINE_ON */
    {
        .pName = "EngineOn",
        .pUserName = "EngineOn",
        .pSmartData = (void *)&Cg_SmartData_EngineOn,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 100U,
        .TagSystemName = (uint8_t)SYS_AC_MANAGER,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "TRUE while the engine runs."
    },

    /* [1] FLIGHT_MODE */
    {
        .pName = "FlightMode",
        .pUserName = "FlightMode",
        .pSmartData = (void *)&Cg_SmartData_FlightMode,
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 101U,
        .TagSystemName = (uint8_t)SYS_AC_AUTOPILOT,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 1U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "0 manual, 1 stabilise, 2 hold, 3 mission, 4 return, 5 land."
    },

    /* [2] ELEVATOR_TRIM */
    {
        .pName = "ElevatorTrim",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_ElevatorTrim,
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_AC_AUTOPILOT,
        .TagResetProof = 1U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 2U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Elevator trim."
    },

    /* [3] MOTOR_RPM */
    {
        .pName = "MotorRpm",
        .pUserName = "MotorRpm",
        .pSmartData = (void *)&Cg_SmartData_MotorRpm,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 102U,
        .TagSystemName = (uint8_t)SYS_GOVERNOR,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Engine speed."
    },

    /* [4] CELL_TEMPERATURE_0 */
    {
        .pName = "CellTemperature[0]",
        .pUserName = "CellTemperature",
        .pSmartData = (void *)&Cg_SmartData_CellTemperature[0],
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 103U,
        .TagSystemName = (uint8_t)SYS_AC_POWER,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Temperature of one battery cell - one per cell."
    },

    /* [5] CELL_TEMPERATURE_1 */
    {
        .pName = "CellTemperature[1]",
        .pUserName = "CellTemperature",
        .pSmartData = (void *)&Cg_SmartData_CellTemperature[1],
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 104U,
        .TagSystemName = (uint8_t)SYS_AC_POWER,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Temperature of one battery cell - one per cell."
    },

    /* [6] CELL_TEMPERATURE_2 */
    {
        .pName = "CellTemperature[2]",
        .pUserName = "CellTemperature",
        .pSmartData = (void *)&Cg_SmartData_CellTemperature[2],
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 105U,
        .TagSystemName = (uint8_t)SYS_AC_POWER,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Temperature of one battery cell - one per cell."
    },

    /* [7] CELL_TEMPERATURE_3 */
    {
        .pName = "CellTemperature[3]",
        .pUserName = "CellTemperature",
        .pSmartData = (void *)&Cg_SmartData_CellTemperature[3],
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 106U,
        .TagSystemName = (uint8_t)SYS_AC_POWER,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Temperature of one battery cell - one per cell."
    },

    /* [8] FLIGHT_TIME */
    {
        .pName = "FlightTime",
        .pUserName = "FlightTime",
        .pSmartData = (void *)&Cg_SmartData_FlightTime,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 107U,
        .TagSystemName = (uint8_t)SYS_AC_MANAGER,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Time in the air since take-off."
    },

    /* [9] ALTITUDE_CM */
    {
        .pName = "AltitudeCm",
        .pUserName = "AltitudeCm",
        .pSmartData = (void *)&Cg_SmartData_AltitudeCm,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 108U,
        .TagSystemName = (uint8_t)SYS_NAV,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Altitude above sea level."
    },

    /* [10] AIRSPEED */
    {
        .pName = "Airspeed",
        .pUserName = "Airspeed",
        .pSmartData = (void *)&Cg_SmartData_Airspeed,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 109U,
        .TagSystemName = (uint8_t)SYS_NAV,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Indicated airspeed."
    },

    /* [11] HOME_LATITUDE */
    {
        .pName = "HomeLatitude",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_HomeLatitude,
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_NAV,
        .TagResetProof = 2U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 3U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Latitude of the home point."
    },

    /* [12] REZA_SAEEDI_BIRTH_YEAR */
    {
        .pName = "RezaSaeedi.BirthYear",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_RezaSaeedi.BirthYear,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 3U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Year of birth - the default is a placeholder."
    },

    /* [13] REZA_SAEEDI_COFFEE_CUPS_PER_DAY */
    {
        .pName = "RezaSaeedi.CoffeeCupsPerDay",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_RezaSaeedi.CoffeeCupsPerDay,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 4U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Cups of coffee a day. Even this stops at 20."
    },

    /* [14] REZA_SAEEDI_BUGS_FIXED_TODAY */
    {
        .pName = "RezaSaeedi.BugsFixedToday",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_RezaSaeedi.BugsFixedToday,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 5U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Bugs fixed today. It only counts up."
    },

    /* [15] REZA_SAEEDI_SLEEP_HOURS */
    {
        .pName = "RezaSaeedi.SleepHours",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_RezaSaeedi.SleepHours,
        .Type = ePARAMETER_TYPE_MONITORING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 6U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 0U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "Hours of sleep last night."
    },

    /* [16] WORK_DAYS_0 */
    {
        .pName = "WorkDays[0]",
        .pUserName = "Work days",
        .pSmartData = (void *)&Cg_SmartData_WorkDays[0],
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 110U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 4U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "The working days of the week, one per element."
    },

    /* [17] WORK_DAYS_1 */
    {
        .pName = "WorkDays[1]",
        .pUserName = "Work days",
        .pSmartData = (void *)&Cg_SmartData_WorkDays[1],
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 111U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 5U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "The working days of the week, one per element."
    },

    /* [18] WORK_DAYS_2 */
    {
        .pName = "WorkDays[2]",
        .pUserName = "Work days",
        .pSmartData = (void *)&Cg_SmartData_WorkDays[2],
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 112U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 6U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "The working days of the week, one per element."
    },

    /* [19] WORK_DAYS_3 */
    {
        .pName = "WorkDays[3]",
        .pUserName = "Work days",
        .pSmartData = (void *)&Cg_SmartData_WorkDays[3],
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 113U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 7U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "The working days of the week, one per element."
    },

    /* [20] WORK_DAYS_4 */
    {
        .pName = "WorkDays[4]",
        .pUserName = "Work days",
        .pSmartData = (void *)&Cg_SmartData_WorkDays[4],
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 114U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)TRUE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 8U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "The working days of the week, one per element."
    },

    /* [21] DAY_OFF */
    {
        .pName = "DayOff",
        .pUserName = NULL,
        .pSmartData = (void *)&Cg_SmartData_DayOff,
        .Type = ePARAMETER_TYPE_SETTING,
        .LogId = 0U,
        .TagSystemName = (uint8_t)SYS_UNKNOWN,
        .TagResetProof = 0U,
        .TagLoggable = (uint8_t)FALSE,
        .TagLogEncryption = (uint8_t)FALSE,
        .TagParamMode = (uint8_t)PARAM_MODE_NONE,
        .StorageIndex = 9U,
        .Tag1 = 0U,
        .Tag2 = 0U,
        .Tag3 = 0U,
        .pDescription = "The day of the week the crew rests."
    }
};

/*
  ==============================================================================
                        ##### Exported Functions #####
  ==============================================================================
*/

/**
 * @brief Initialises the parameter list and every smart-data object.
 *
 * @return uint8_t 0 on success, otherwise a non-zero error code.
 */
uint8_t fParameterList_Init(void) {

    uint8_t result = 0U;

    result = fCgSmartData_Init();
    if (result != 0U) {
        return result;
    }

    result = fParameterList_InitCompletedCallback();
    if (result != 0U) {
        return result;
    }

    return result;

}

/**
 * @brief Called once the parameter list has been initialised.
 *
 * @note  Implement this function in the application layer without the weak specifier to hook into the initialisation.
 * @return uint8_t 0 on success, otherwise a non-zero error code.
 */
PARAMETER_LIST_WEAK uint8_t fParameterList_InitCompletedCallback(void) {

    return 0U;

}

/**
 * @brief Returns the number of parameters in the list.
 *
 * @return uint16_t Always PARAMETER_LIST_QTY.
 */
uint16_t fParameterList_GetQuantity(void) {

    return (uint16_t)PARAMETER_LIST_QTY;

}

/**
 * @brief Returns the descriptor of the parameter at *index*.
 *
 * @param index Index of the parameter, see 'cg_parameter_list_defines.h'.
 * @return const sParameterDescriptor* NULL when the index is out of range.
 */
const sParameterDescriptor * fParameterList_GetByIndex(uint16_t index) {

    if (index >= (uint16_t)PARAMETER_LIST_QTY) {
        return NULL;
    }

    return &ParameterList[index];

}

/**
 * @brief Returns the descriptor of the parameter called *pName*.
 *
 * @param pName Name of the parameter; a field of a structure is  *              listed under its dotted name, e.g. "Position.Home.Lat".
 * @return const sParameterDescriptor* NULL when no such parameter exists.
 */
const sParameterDescriptor * fParameterList_GetByName(const char *pName) {

    uint16_t index = 0U;

    if (pName == NULL) {
        return NULL;
    }

    for (index = 0U; index < (uint16_t)PARAMETER_LIST_QTY; index++) {
        if (strcmp(ParameterList[index].pName, pName) == 0) {
            return &ParameterList[index];
        }
    }

    return NULL;

}

/**
 * @brief Total number of bytes reserved by the 'SystemName' tag.
 *
 * @note  This is the sum over every parameter that carries the tag, each one taking sizeof(value) x array size bytes.
 * @return uint32_t Always PARAMETER_LIST_TAG_SYSTEM_NAME_SIZE.
 */
uint32_t fParameterList_GetSystemNameSize(void) {

    return (uint32_t)PARAMETER_LIST_TAG_SYSTEM_NAME_SIZE;

}

/**
 * @brief Total number of bytes reserved by the 'ResetProof' tag.
 *
 * @note  This is the sum over every parameter that carries the tag, each one taking sizeof(value) x array size bytes.
 * @return uint32_t Always PARAMETER_LIST_TAG_RESET_PROOF_SIZE.
 */
uint32_t fParameterList_GetResetProofSize(void) {

    return (uint32_t)PARAMETER_LIST_TAG_RESET_PROOF_SIZE;

}

/**
 * @brief Total number of bytes reserved by the 'Loggable' tag.
 *
 * @note  This is the sum over every parameter that carries the tag, each one taking sizeof(value) x array size bytes.
 * @return uint32_t Always PARAMETER_LIST_TAG_LOGGABLE_SIZE.
 */
uint32_t fParameterList_GetLoggableSize(void) {

    return (uint32_t)PARAMETER_LIST_TAG_LOGGABLE_SIZE;

}

/**
 * @brief Total number of bytes reserved by the 'ParamMode' tag.
 *
 * @note  This is the sum over every parameter that carries the tag, each one taking sizeof(value) x array size bytes.
 * @return uint32_t Always PARAMETER_LIST_TAG_PARAM_MODE_SIZE.
 */
uint32_t fParameterList_GetParamModeSize(void) {

    return (uint32_t)PARAMETER_LIST_TAG_PARAM_MODE_SIZE;

}

/**
 * @brief Total number of bytes reserved by the 'StorageIndex' tag.
 *
 * @note  This is the sum over every parameter that carries the tag, each one taking sizeof(value) x array size bytes.
 * @return uint32_t Always PARAMETER_LIST_TAG_STORAGE_INDEX_SIZE.
 */
uint32_t fParameterList_GetStorageIndexSize(void) {

    return (uint32_t)PARAMETER_LIST_TAG_STORAGE_INDEX_SIZE;

}

/*
  ==============================================================================
                        ##### Private Functions #####
  ==============================================================================
*/

/* === Copyright (c) 2026 FAS === EOF === */
