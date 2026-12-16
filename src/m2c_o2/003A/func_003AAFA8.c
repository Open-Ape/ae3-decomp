#include "common.h"
#include "m2c_macros.h"
s32 func_003ABF68(u16 *, s32, s32, void *, f32);
u16 *func_003AC068(void *, f32 *, f32);

void func_003AAFA8(void *arg0, s32 arg1, s32 arg2, f32 time) {
    s32 input;
    s32 current;
    s32 output;
    s32 offset;
    u16 count;
    u32 remaining;

    count = M2C_FIELD(arg0, u16 *, 0x14);
    if (count != 0) {
        output = arg1;
        remaining = count;
        offset = 0;
        do {
            remaining -= 1;
            input = M2C_FIELD(arg0, s32 *, 0x1C) + offset;
            u16 *keys = func_003AC068((void *)input, M2C_FIELD(arg0, f32 **, 0x24), time);
            current = output;
            output += 0x30;
            func_003ABF68(keys, current, arg2, arg0, time);
            offset += 0xC;
        } while (remaining != 0);
    }
}
