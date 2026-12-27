#include "common.h"
#include "m2c_macros.h"

M2C_UNK IfcReviveEx_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ReviveExEntity_vtable;

void ReviveExEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ReviveExEntity_vtable;
    IfcReviveEx_destruct((u8 *)arg0 + 0xA0);
    *var_s0 = &Entity_vtable;
    return;
}
