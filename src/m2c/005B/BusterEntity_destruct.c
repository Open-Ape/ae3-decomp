#include "common.h"
#include "m2c_macros.h"

M2C_UNK ModelNode_destruct();
extern void *D_00697C34;
extern s32 Entity_vtable;
extern s32 BusterEntity_vtable;

void BusterEntity_destruct(s32 **arg0) {
    s32 **var_s0;

    *arg0 = &BusterEntity_vtable;
    var_s0 = arg0;
    D_00697C34 = NULL;
    ModelNode_destruct((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    return;
}
