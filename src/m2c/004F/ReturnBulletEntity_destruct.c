#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK ReturnBulletEntity_vtable;

void ReturnBulletEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &ReturnBulletEntity_vtable;
    var_s0 = arg0;
    ReturnBulletEntity_onKill(arg0);
    EntityHandle_destruct((u8 *)var_s0 + 0xb8);
    EntityHandle_destruct((u8 *)var_s0 + 0xb0);
    *var_s0 = &Entity_vtable;
    return;
}
