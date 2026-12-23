#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
extern s128 D_006A3638;
extern s128 D_006A3A88;

void func_0045230C(s128 **arg0) {
    s128 **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A3A88;
    EntityHandle_destruct((u8 *)arg0 + 8);
    *var_s0 = &D_006A3638;
    return;
}
