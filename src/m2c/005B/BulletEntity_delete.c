#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK operator_delete();
extern s32 Entity_vtable;
extern s32 BulletEntity_vtable;

/* Destroys a special shot of the player and frees its memory. */
void BulletEntity_delete(s32 **arg0) {
    s32 **var_s0;

    var_s0 = arg0;
    *var_s0 = &BulletEntity_vtable;
    EntityHandle_destruct((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
