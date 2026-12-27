#include "common.h"
#include "m2c_macros.h"

M2C_UNK ValueInterface_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK LightHandlerEntity_vtable;

void LightHandlerEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &LightHandlerEntity_vtable;
    ValueInterface_destruct((u8 *)arg0 + 0x2B0);
    *var_s0 = &Entity_vtable;
    return;
}
