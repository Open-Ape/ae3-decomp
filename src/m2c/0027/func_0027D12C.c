#include "common.h"
#include "m2c_macros.h"

void **func_0027CCFC(void *, s32);                             /* extern */

void func_0027D12C(void *arg0, s32 arg1, s128 arg2) {
    void **temp_v0;

    temp_v0 = func_0027CCFC(arg0, arg1);
    M2C_FIELD(*temp_v0, void (**)(void **, s128), 0x18)(temp_v0, arg2);
}
