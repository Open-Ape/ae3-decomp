#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK func_0041A3B0();
extern M2C_UNK Entity_vtable;
extern M2C_UNK BulletEntity_006B3CE0_vtable;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void BulletEntity_sling_bomb_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &BulletEntity_006B3CE0_vtable;
    EntityHandle_destruct((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
