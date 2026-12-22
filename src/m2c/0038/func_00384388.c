#include "common.h"
#include "m2c_macros.h"

void *func_001D2144();                   /* extern */
M2C_UNK func_0035AB88();  /* extern */
s32 func_0038435C();                             /* extern */

void *func_00384388(void *arg0, s32 arg1, M2C_UNK *arg2) {
    u8 sp[0x20];
    s32 temp_s0;
    void *temp_v0;

    temp_s0 = func_0038435C(arg1);
    func_0035AB88(sp, arg2);
    temp_v0 = func_001D2144(temp_s0, sp);
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    return arg0;
}
