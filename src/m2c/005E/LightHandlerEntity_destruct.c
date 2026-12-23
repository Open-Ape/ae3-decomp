#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038A93C();
extern M2C_UNK Entity_vtable;
extern M2C_UNK LightHandlerEntity_vtable;

void LightHandlerEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &LightHandlerEntity_vtable;
    func_0038A93C((u8 *)arg0 + 0x2B0);
    *var_s0 = &Entity_vtable;
    return;
}
