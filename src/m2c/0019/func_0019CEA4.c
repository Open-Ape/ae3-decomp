#include "common.h"
#include "m2c_macros.h"

s32 func_00277C40(void *, const void *);                     /* extern */
M2C_UNK func_0035AB88();                 /* extern */

void func_0019CEA4(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    func_0035AB88(sp, arg2);
    temp_v0 = func_00277C40((void *)arg1, sp);
    M2C_FIELD(arg0, s32 *, 0xE0) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, s32 *, 0) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
}
