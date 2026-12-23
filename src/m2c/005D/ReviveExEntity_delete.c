#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003766DC();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ReviveExEntity_vtable;

void ReviveExEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ReviveExEntity_vtable;
    func_003766DC((u8 *)arg0 + 0xA0);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
