#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005B0894(void *, s32, void *, f32);                            /* extern */
extern M2C_UNK D_006B3B70;

void func_005B090C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 argf0) {
    func_005B0894(arg0, arg1, arg2, argf0);
    M2C_FIELD(arg0, s32 *, 0x6C) = arg3;
    M2C_FIELD(arg0, s32 *, 0x70) = arg4;
    M2C_FIELD(arg0, void **, 0) = &D_006B3B70;
    M2C_FIELD(arg0, s32 *, 0x74) = -1;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
}
