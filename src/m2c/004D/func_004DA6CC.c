#include "common.h"
#include "m2c_macros.h"

void func_004DAE44();                     /* static */

void func_004DA6CC(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_004DAE44(arg0 + 0x60);
    M2C_FIELD(var_s0, s8 *, 0xF0) = 0;
    M2C_FIELD(var_s0, s8 *, 0x48) = 0;
    M2C_FIELD(var_s0, s32 *, 0x4C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x50) = 0;
    return;
}
