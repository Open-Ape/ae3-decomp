#include "common.h"
#include "m2c_macros.h"

s32 func_0042A520(M2C_UNK, s32);                    /* extern */
M2C_UNK func_0042C730(s32, s32, s32, M2C_UNK);      /* extern */

void func_00419E08(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_s2;

    temp_s2 = func_0042A520(0, M2C_FIELD(arg0, s32 *, 0xC));
    func_0042C730(arg1, arg2, arg3, (arg4));
    func_0042A520(0, temp_s2);
}
