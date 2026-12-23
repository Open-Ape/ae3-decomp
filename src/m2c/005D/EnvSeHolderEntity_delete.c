#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00375A70();
void func_0037D6B8();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnvSeHolderEntity_vtable;

void EnvSeHolderEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &EnvSeHolderEntity_vtable;
    func_0037D6B8((u8 *)arg0 + 0x88);
    func_00375A70((u8 *)var_s0 + 0x80);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
