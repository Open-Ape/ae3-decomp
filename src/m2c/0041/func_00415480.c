#include "common.h"
#include "m2c_macros.h"

void func_004165C0();                /* static */

void func_00415480(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_004165C0(arg0 + 0xA8);
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    M2C_FIELD(var_s0, s32 *, 0xA0) = 0;
}
