#include "common.h"
#include "m2c_macros.h"

void func_00353560(void *, s128, s128, s32);

s32 func_00350264(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_00353560(M2C_FIELD(arg0, void **, 0x40C), M2C_FIELD(arg0, s128 *, 0x580), (s128)0, 1);
    return M2C_FIELD(M2C_FIELD(var_s0, void **, 0x40C), s32 *, 8) > 0;
}
