#include "common.h"

typedef struct {
    u8 reserved_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
} Record;

Record *func_004FE85C(Record *dest, const Record *source) {
    dest->field_4 = source->field_4;
    dest->field_8 = source->field_8;
    dest->field_C = source->field_C;
    dest->field_10 = source->field_10;
    dest->field_11 = source->field_11;
    return dest;
}
