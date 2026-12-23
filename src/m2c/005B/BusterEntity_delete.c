#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033A1D0();
M2C_UNK func_0041A3B0();
extern void *D_00697C34;
extern s32 Entity_vtable;
extern s32 BusterEntity_vtable;

void BusterEntity_delete(s32 **arg0) {
    s32 **var_s0;

    *arg0 = &BusterEntity_vtable;
    var_s0 = arg0;
    D_00697C34 = NULL;
    func_0033A1D0((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
