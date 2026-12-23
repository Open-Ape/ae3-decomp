#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK func_0041A3B0();
extern s32 Entity_vtable;
extern s32 BulletEntity_006B3CE0_vtable;

void BulletEntity_006B3CE0_delete(s32 **arg0) {
    s32 **var_s0;

    var_s0 = arg0;
    *var_s0 = &BulletEntity_006B3CE0_vtable;
    EntityHandle_destruct((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
