#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00352A6C();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK NinjaChildEntity_vtable;

void NinjaChildEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &NinjaChildEntity_vtable;
    func_00352A6C((u8 *)arg0 + 0x340);
    func_0058DE6C((u8 *)var_s0 + 0x330);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
