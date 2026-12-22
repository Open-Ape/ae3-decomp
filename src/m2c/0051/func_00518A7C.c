#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8(s32);                         /* extern */

void func_00518A7C(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg2, s32 *, 0x5C);
    if (temp_t7 != 0) {
        func_0041A3D8(temp_t7);
    }
}
