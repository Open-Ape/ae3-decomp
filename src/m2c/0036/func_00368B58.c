#include "common.h"
#include "m2c_macros.h"

void func_00368B58(void *arg0) {
    void *var_s0;

    M2C_FIELD(arg0, s32 *, 0) = 0x5010;
    M2C_FIELD(arg0, s32 *, 4) = 0x1E0000;
    var_s0 = arg0;
    func_0036843C(arg0);
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    return;
}
