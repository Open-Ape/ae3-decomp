#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK func_0041A3B0();
void ReturnBulletEntity_onKill();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ReturnBulletEntity_vtable;

void ReturnBulletEntity_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &ReturnBulletEntity_vtable;
    var_s0 = arg0;
    ReturnBulletEntity_onKill(arg0);
    EntityHandle_destruct((u8 *)var_s0 + 0xB8);
    EntityHandle_destruct((u8 *)var_s0 + 0xB0);
    *var_s0 = &Entity_vtable;
    func_0041A3B0(var_s0);
    return;
}
