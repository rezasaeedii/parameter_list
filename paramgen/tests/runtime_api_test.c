/* run_runtime_test.py supplies the type and its two public function prefixes. */
#include "test_type.h"
#include "parameter_descriptor.h"
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CHECK(expr) do {                                                            \
    if (!(expr)) {                                                                  \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr);                  \
        return 1;                                                                   \
    }                                                                               \
} while (0)

static SmartData data;
static sSmartDataCore different = { .TypeInfo = { .Type = eSMART_DATA_TYPE_INVALID } };
static const sParameterDescriptor rows[] = {
    { .pSmartData = &data }, { .pSmartData = &different }, { .pSmartData = NULL }
};
static uint64_t now;
static unsigned notifications;
static void *lastSender;
static void *lastArgs;

uint64_t fChrono_GetContinuousTickUs(void) { return now; }

const sParameterDescriptor *fParameterList_GetByIndex(uint16_t index) {
    return index < sizeof(rows) / sizeof(rows[0]) ? &rows[index] : NULL;
}

void fParameterDescriptor_ParameterWriteCompletedCallback(void *sender, void *args) {
    ++notifications;
    lastSender = sender;
    lastArgs = args;
}

#if IS_INTEGER
static bool_t allowed(const void *value) { return *(const Value *)value != 3; }
#endif

static eSmartDataStatus construct(SmartData *object, Value initial) {
#if IS_BOOL
    return SD(Ctor)(object, initial);
#elif IS_INTEGER
    return SD(Ctor)(object, 0, 10, initial, 1, "mm", allowed);
#else
    return SD(Ctor)(object, 0, 10, initial, 1, "mm");
#endif
}

static int test_smart_data(void) {
    Value zero = 0, one = 1, out = 0;
    size_t size = 0;
    uint64_t stamp = 99;
    unsigned id;

    CHECK(construct(NULL, zero) == eSMART_DATA_ERROR_NULL_POINTER);
    CHECK(construct(&data, zero) == eSMART_DATA_OK);
    CHECK(fSmartData_GetType(NULL) == eSMART_DATA_TYPE_INVALID);
    CHECK(fSmartData_GetType(&data) == TYPE_ID);
    CHECK(SD(GetSmartDataSize)(&data, &size) == eSMART_DATA_OK && size == sizeof(data));
    CHECK(SD(GetValueSize)(&data, &size) == eSMART_DATA_OK && size == sizeof(Value));
    CHECK(!SD(HasBeenWrittenSoFar)(&data) && !SD(HasBeenWrittenSoFar)(NULL));
    CHECK(SD(GetTimestamp)(&data, &stamp) == eSMART_DATA_OK && stamp == 0);
    CHECK(SD(Read)(&data, &out) == eSMART_DATA_OK && out == zero);

    now = 100;
    CHECK(SD(Write)(&data, &one) == eSMART_DATA_OK);
    CHECK(SD(HasBeenWrittenSoFar)(&data));
    CHECK(SD(ReadAndGetTimestampUs)(&data, &out, &stamp) == eSMART_DATA_OK);
    CHECK(out == one && stamp == now && data._core.LastReadTimestampUs == now);
    CHECK(SD(WriteIfChanged)(&data, &one) == eSMART_DATA_ERROR_DATA_NOT_CHANGED);
    CHECK(SD(WriteIfChanged)(&data, &zero) == eSMART_DATA_OK);
    CHECK(SD(WriteIfChangedWithTimestampUs)(&data, &one, 104) == eSMART_DATA_OK);
    CHECK(SD(WriteIfChangedWithTimestampUs)(&data, &one, 500) == eSMART_DATA_ERROR_DATA_NOT_CHANGED);
    CHECK(SD(ReadIfChanged)(&data, &zero, &out) == eSMART_DATA_OK && out == one);
    out = zero;
    stamp = 99;
    CHECK(SD(ReadIfChanged)(&data, &one, &out) == eSMART_DATA_ERROR_DATA_NOT_CHANGED);
    CHECK(SD(ReadIfChangedAndGetTimestampUs)(&data, &one, &out, &stamp)
          == eSMART_DATA_ERROR_DATA_NOT_CHANGED);
    CHECK(out == zero && stamp == 99);
    CHECK(SD(ReadIfChangedAndGetTimestampUs)(&data, &zero, &out, &stamp) == eSMART_DATA_OK);
    CHECK(out == one && stamp == 104);

    CHECK(SD(ReadIfIsNewerThanTimestampUs)(&data, &out, 104) == eSMART_DATA_ERROR_NO_NEW_DATA);
    CHECK(SD(ReadIfIsNewerThanTimestampUs)(&data, &out, 103) == eSMART_DATA_OK);
    CHECK(SD(ReadIfIsNewerThanTimestampUsAndGetTimestampUs)(&data, &out, 103, &stamp)
          == eSMART_DATA_OK && stamp == 104);
    now = 110;
    CHECK(SD(ReadIfIsUpdatedWithinUs)(&data, &out, 5) == eSMART_DATA_ERROR_NO_NEW_DATA);
    CHECK(SD(ReadIfIsUpdatedWithinUs)(&data, &out, 6) == eSMART_DATA_OK);
    CHECK(SD(ReadIfIsUpdatedWithinUsAndGetTimestampUs)(&data, &out, 6, &stamp)
          == eSMART_DATA_OK && stamp == 104);

    for (id = 0; id < eSMART_DATA_USER_ID_QTY; ++id) {
        eSmartDataUserId reader = (eSmartDataUserId)id;
        CHECK(SD(ReadIfIsNewForIdAndGetTimestamp)(&data, &out, reader, &stamp) == eSMART_DATA_OK);
        CHECK(out == one && stamp == 104);
        CHECK(SD(ReadIfIsNewForId)(&data, &out, reader) == eSMART_DATA_ERROR_NO_NEW_DATA);
    }
    CHECK(SD(ReadIfIsNewForId)(&data, &out, eSMART_DATA_USER_ID_QTY)
          == eSMART_DATA_ERROR_INVALID_USER_NUMBER);
    CHECK(SD(WriteWithTimestampUs)(&data, &zero, 1) == eSMART_DATA_OK);
    CHECK(SD(ReadIfIsNewForId)(&data, &out, eSMART_DATA_USER_ID_32) == eSMART_DATA_OK && out == zero);
    CHECK(SD(ReadIfIsNewerThanTimestampUs)(&data, &out, UINT64_MAX) == eSMART_DATA_OK);

    CHECK(SD(SetDefaultValue)(&data, &one) == eSMART_DATA_OK);
    CHECK(SD(GetDefaultValue)(&data, &out) == eSMART_DATA_OK && out == one);
    CHECK(SD(Rst)(NULL) == eSMART_DATA_ERROR_NULL_POINTER);
    CHECK(SD(Rst)(&data) == eSMART_DATA_OK);
    CHECK(data.Value == one && !SD(HasBeenWrittenSoFar)(&data));
    CHECK(data._core.TimestampUs == 0 && data._core.LastReadTimestampUs == 0);
    CHECK(data._core.ReadWriteStatus.UserFlags == UINT32_MAX && fSmartData_GetType(&data) == TYPE_ID);
    CHECK(SD(Rst)(&data) == eSMART_DATA_OK);
    CHECK(SD(ReadIfIsNewForId)(&data, &out, eSMART_DATA_USER_ID_32) == eSMART_DATA_OK && out == one);
    CHECK(SD(ReadIfIsNewForId)(&data, &out, eSMART_DATA_USER_ID_32) == eSMART_DATA_ERROR_NO_NEW_DATA);
    CHECK(SD(ReadIfIsNewForIdAndGetTimestamp)(&data, &out, eSMART_DATA_USER_ID_1, NULL)
          == eSMART_DATA_ERROR_NULL_POINTER);
    CHECK(SD(ReadIfIsNewForId)(&data, &out, eSMART_DATA_USER_ID_1) == eSMART_DATA_OK);
    CHECK(SD(Write)(NULL, &one) == eSMART_DATA_ERROR_NULL_POINTER);
    CHECK(SD(Write)(&data, NULL) == eSMART_DATA_ERROR_NULL_POINTER);
    CHECK(SD(Read)(&data, NULL) == eSMART_DATA_ERROR_NULL_POINTER);
    return 0;
}

static int test_descriptor(void) {
    Value zero = 0, one = 1, out = 0;
    uint64_t stamp = 0;
    bool_t written = TRUE;
    CHECK(construct(&data, zero) == eSMART_DATA_OK);
    CHECK(PL(Rst)(3) == ePARAMETER_DESCRIPTOR_ERROR_INDEX);
    CHECK(PL(Rst)(1) == ePARAMETER_DESCRIPTOR_ERROR_TYPE);
    CHECK(PL(Rst)(2) == ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE);
    CHECK(PL(Read)(2, &out) == ePARAMETER_DESCRIPTOR_ERROR_NULL_REFERENCE);
    CHECK(PL(Write)(1, one) == ePARAMETER_DESCRIPTOR_ERROR_TYPE);
    CHECK(PL(Read)(0, NULL) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(PL(HasBeenWrittenSoFar)(0, NULL) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(PL(HasBeenWrittenSoFar)(0, &written) == ePARAMETER_DESCRIPTOR_OK && !written);

    now = 40;
    CHECK(PL(Write)(0, one) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(Read)(0, &out) == ePARAMETER_DESCRIPTOR_OK && out == one);
    CHECK(PL(GetTimestamp)(0, &stamp) == ePARAMETER_DESCRIPTOR_OK && stamp == now);
    CHECK(PL(WriteWithTimestampUs)(0, zero, 45) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(ReadAndGetTimestampUs)(0, &out, &stamp) == ePARAMETER_DESCRIPTOR_OK && out == zero && stamp == 45);
    CHECK(PL(WriteIfChanged)(0, zero) == ePARAMETER_DESCRIPTOR_ERROR_WRITE);
    CHECK(PL(WriteIfChanged)(0, one) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(WriteIfChangedWithTimestampUs)(0, zero, 50) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(WriteIfChangedWithTimestampUs)(0, zero, 80) == ePARAMETER_DESCRIPTOR_ERROR_WRITE);
    CHECK(PL(ReadIfChanged)(0, &zero, &out) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(PL(ReadIfChanged)(0, &one, &out) == ePARAMETER_DESCRIPTOR_OK && out == zero);
    CHECK(PL(ReadIfChangedAndGetTimestampUs)(0, &one, &out, &stamp)
          == ePARAMETER_DESCRIPTOR_OK && out == zero && stamp == 50);
    CHECK(PL(ReadIfIsNewerThanTimestampUs)(0, &out, 50) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(PL(ReadIfIsNewerThanTimestampUs)(0, &out, 49) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(ReadIfIsNewerThanTimestampUsAndGetTimestampUs)(0, &out, 49, &stamp)
          == ePARAMETER_DESCRIPTOR_OK && stamp == 50);
    now = 60;
    CHECK(PL(ReadIfIsUpdatedWithinUs)(0, &out, 9) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(PL(ReadIfIsUpdatedWithinUs)(0, &out, 10) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(ReadIfIsUpdatedWithinUsAndGetTimestampUs)(0, &out, 10, &stamp)
          == ePARAMETER_DESCRIPTOR_OK && stamp == 50);
    CHECK(PL(ReadIfIsNewForId)(0, &out, ePARAMETER_DESCRIPTOR_USER_ID_32) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(ReadIfIsNewForId)(0, &out, ePARAMETER_DESCRIPTOR_USER_ID_32) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(PL(ReadIfIsNewForIdAndGetTimestamp)(0, &out, ePARAMETER_DESCRIPTOR_USER_ID_1, &stamp)
          == ePARAMETER_DESCRIPTOR_OK && stamp == 50);
    CHECK(PL(ReadIfIsNewForId)(0, &out, ePARAMETER_DESCRIPTOR_USER_ID_QTY) == ePARAMETER_DESCRIPTOR_ERROR_READ);
    CHECK(notifications == 0);
    CHECK(PL(WriteAndNotify)(0, one) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(notifications == 1 && lastSender == &rows[0] && lastArgs == NULL);
    CHECK(PL(HasBeenWrittenSoFar)(0, &written) == ePARAMETER_DESCRIPTOR_OK && written);
    CHECK(PL(Rst)(0) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(Read)(0, &out) == ePARAMETER_DESCRIPTOR_OK && out == zero);
    CHECK(PL(HasBeenWrittenSoFar)(0, &written) == ePARAMETER_DESCRIPTOR_OK && !written);
    CHECK(PL(GetTimestamp)(0, &stamp) == ePARAMETER_DESCRIPTOR_OK && stamp == 0);
    CHECK(data._core.ReadWriteStatus.UserFlags == UINT32_MAX && notifications == 1);
    return 0;
}

#if !IS_BOOL
static int test_limits(void) {
    Value two = 2, four = 4, eight = 8, outside = 11, out = 0;
    unsigned before = notifications;
    CHECK(construct(&data, outside) == eSMART_DATA_ERROR_DEFAULT_VALUE_OUT_OF_RANGE);
    CHECK(construct(&data, two) == eSMART_DATA_OK);
    CHECK(SD(SetMinValue)(&data, &two) == eSMART_DATA_OK);
    CHECK(SD(SetMaxValue)(&data, &eight) == eSMART_DATA_OK);
    CHECK(SD(SetResolution)(&data, &two) == eSMART_DATA_OK);
    CHECK(SD(SetDefaultValue)(&data, &four) == eSMART_DATA_OK);
    CHECK(SD(WriteWithTimestampUs)(&data, &eight, 80) == eSMART_DATA_OK);
    CHECK(SD(SetMinValue)(&data, &outside) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    CHECK(SD(SetMaxValue)(&data, &out) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    CHECK(SD(SetDefaultValue)(&data, &outside) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    CHECK(PL(WriteAndNotify)(0, outside) == ePARAMETER_DESCRIPTOR_ERROR_WRITE);
    CHECK(data.Value == eight && data._core.TimestampUs == 80 && notifications == before);
    CHECK(PL(Rst)(0) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(SD(Verify)(&data) == eSMART_DATA_OK && data.Value == four);
    CHECK(SD(GetDefaultValue)(&data, &out) == eSMART_DATA_OK && out == four);
    CHECK(SD(GetResolution)(&data, &out) == eSMART_DATA_OK && out == two);
    CHECK(SD(GetMinValue)(&data, &out) == eSMART_DATA_OK && out == two);
    CHECK(SD(GetMaxValue)(&data, &out) == eSMART_DATA_OK && out == eight);
    CHECK(strcmp(data.pUnit, "mm") == 0);
#if IS_INTEGER
    {
        Value hole = 3;
        CHECK(construct(&data, hole) == eSMART_DATA_ERROR_DEFAULT_VALUE_OUT_OF_RANGE);
        CHECK(SD(Write)(&data, &hole) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
        CHECK(PL(Write)(0, hole) == ePARAMETER_DESCRIPTOR_ERROR_WRITE);
        CHECK(SD(SetDefaultValue)(&data, &hole) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    }
#endif
    /* The stored default is still used if the application later narrows the range. */
    CHECK(SD(SetMinValue)(&data, &eight) == eSMART_DATA_OK);
    CHECK(SD(Write)(&data, &eight) == eSMART_DATA_OK);
    CHECK(SD(Rst)(&data) == eSMART_DATA_OK && data.Value == four);
    CHECK(SD(Verify)(&data) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    return 0;
}

static int test_native_range(void) {
    Value low = TYPE_MIN, high = TYPE_MAX, out = 0;
#if IS_INTEGER
    CHECK(SD(Ctor)(&data, low, high, 0, 1, NULL, NULL) == eSMART_DATA_OK);
#else
    CHECK(SD(Ctor)(&data, low, high, 0, 1, NULL) == eSMART_DATA_OK);
#endif
    CHECK(data.pUnit != NULL && data.pUnit[0] == '\0');
    CHECK(PL(Write)(0, high) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(SD(Read)(&data, &out) == eSMART_DATA_OK && out == high);
    CHECK(SD(Write)(&data, &low) == eSMART_DATA_OK);
    CHECK(PL(Read)(0, &out) == ePARAMETER_DESCRIPTOR_OK && out == low);
    return 0;
}
#endif

#if IS_FLOAT
static int test_nan(void) {
    Value missing = NAN, zero = 0, high = 100, below = -1, above = 101, out = 0;
    uint64_t stamp = 0;

    CHECK(SD(Ctor)(&data, zero, high, missing, 1, NULL) == eSMART_DATA_OK);
    CHECK(SD(GetDefaultValue)(&data, &out) == eSMART_DATA_OK && isnan(out));
    CHECK(SD(Read)(&data, &out) == eSMART_DATA_OK && isnan(out));
    CHECK(SD(Verify)(&data) == eSMART_DATA_OK);
    CHECK(SD(SetDefaultValue)(&data, &zero) == eSMART_DATA_OK);
    CHECK(PL(Rst)(0) == ePARAMETER_DESCRIPTOR_OK && data.Value == zero);
    CHECK(SD(Write)(&data, &missing) == eSMART_DATA_OK);
    CHECK(PL(WriteWithTimestampUs)(0, missing, 125) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(ReadAndGetTimestampUs)(0, &out, &stamp) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(isnan(out) && stamp == 125);
    CHECK(SD(SetDefaultValue)(&data, &missing) == eSMART_DATA_OK);
    CHECK(PL(Write)(0, zero) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(PL(Rst)(0) == ePARAMETER_DESCRIPTOR_OK);
    CHECK(isnan(data.Value) && data._core.TimestampUs == 0 && !SD(HasBeenWrittenSoFar)(&data));

    CHECK(SD(SetMinValue)(&data, &missing) == eSMART_DATA_OK);
    CHECK(SD(GetMinValue)(&data, &out) == eSMART_DATA_OK && isnan(out));
    CHECK(SD(Write)(&data, &below) == eSMART_DATA_OK);
    CHECK(SD(Write)(&data, &above) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    CHECK(SD(SetMinValue)(&data, &zero) == eSMART_DATA_OK);
    CHECK(SD(SetMaxValue)(&data, &missing) == eSMART_DATA_OK);
    CHECK(SD(GetMaxValue)(&data, &out) == eSMART_DATA_OK && isnan(out));
    CHECK(SD(Write)(&data, &above) == eSMART_DATA_OK);
    CHECK(SD(Write)(&data, &below) == eSMART_DATA_ERROR_VALUE_OUT_OF_RANGE);
    CHECK(SD(Ctor)(&data, missing, high, below, 1, NULL) == eSMART_DATA_OK);
    CHECK(SD(Ctor)(&data, zero, missing, above, 1, NULL) == eSMART_DATA_OK);
    return 0;
}
#endif

int main(void) {
    if (test_smart_data() || test_descriptor()) return 1;
#if !IS_BOOL
    if (test_limits() || test_native_range()) return 1;
#endif
#if IS_FLOAT
    if (test_nan()) return 1;
#endif
    return 0;
}
