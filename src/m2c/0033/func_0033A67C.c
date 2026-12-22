#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0033A6D4();      /* static */

void func_0033A67C(s32 *arg0, s32 arg1, void *arg2) {
    M2C_UNK *temp_v0;

    if (*arg0 != 0) {
        if (arg1 >= 0) {
            temp_v0 = func_0033A6D4(arg0, arg1);
            M2C_FIELD(temp_v0, s128 *, 0) = (s128) M2C_FIELD(arg2, s128 *, 0);
            M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
            M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0x20);
            M2C_FIELD(temp_v0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0x30);
        }
    }
}
