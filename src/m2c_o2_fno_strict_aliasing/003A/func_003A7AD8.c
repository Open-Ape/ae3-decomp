#include "common.h"
#include "m2c_macros.h"

s32 func_003A7620(void *);

u32 func_003A7AD8(void *table, f32 *output, s32 index)
{
    u32 row = index & 0xFFFF;
    u32 result = 0xFFFF;

    if (func_003A7620(table) == 0 && row < M2C_FIELD(table, u16 *, 0x14)) {
        void *entry = (void *)(row * 0xC + M2C_FIELD(table, u32 *, 0x1C));
        s32 stride = M2C_FIELD(table, u16 *, 0x12);
        u16 count = M2C_FIELD(entry, u16 *, 6);
        u16 *indices = M2C_FIELD(entry, u16 **, 8);
        if (count != 0) {
            u32 bytes = stride * 2;
            f32 *dest = output;
            s32 remaining = count;

            do {
                s32 value;
                --remaining;
                value = *indices;
                indices = (u16 *)((u8 *)indices + bytes);
                *dest++ = M2C_FIELD(table, f32 **, 0x24)[value];
            } while (remaining != 0);
        }
        result = row;
    }
    return result;
}
