#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003B9D78(s32, s32, f32);

void func_003B9E60(void *arg0, s32 arg1, f32 fparg0) {
    u8 *cursor;
    s32 value;
    s32 current_offset;
    u8 *end;
    s32 offset;
    void *table;

    offset = arg1;
    table = M2C_FIELD(arg0, void **, 8);
    cursor = M2C_FIELD(table, u8 **, 8);
    end = cursor + ((u32) (M2C_FIELD(table, s32 *, 4) << 8) >> 4);
    do {
        value = *(s32 *)cursor;
        current_offset = offset;
        cursor += 0x10;
        offset += 0x10;
        func_003B9D78(value, current_offset, fparg0);
    } while (cursor != end);
}
