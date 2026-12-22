#include "common.h"
#include "m2c_macros.h"

void func_00518E24(void *arg0, s32 arg1, s32 arg2) {
    void (***temp_a0)(void *, s32);

    temp_a0 = M2C_FIELD(arg0, void (****)(void *, s32), 4);
    (**temp_a0)(temp_a0, arg2);
    return;
}
