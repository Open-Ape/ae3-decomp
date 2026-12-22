#include "common.h"
#include "m2c_macros.h"

f32 *func_0010FD24();                              /* extern */

void func_00110D60(s32 arg0, void *arg1) {
    f32 *src;
    f32 a, b;

    src = func_0010FD24();
    M2C_FIELD(arg1, f32 *, 0x220) = src[0];
    M2C_FIELD(arg1, f32 *, 0x224) = src[1];
    M2C_FIELD(arg1, f32 *, 0x204) = src[2];
    M2C_FIELD(arg1, f32 *, 0x210) = src[5];
    a = src[4];
    b = src[3];
    M2C_FIELD(arg1, f32 *, 0x208) = a;
    M2C_FIELD(arg1, f32 *, 0x20C) = b;
    b = src[7];
    a = src[6];
    M2C_FIELD(arg1, f32 *, 0x214) = b;
    M2C_FIELD(arg1, f32 *, 0x218) = a;
}
