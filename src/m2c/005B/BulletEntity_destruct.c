#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
extern s32 Entity_vtable;
extern s32 BulletEntity_vtable;

/* Destroys a special shot of the player and gives up its hold on the real bullet. */
void BulletEntity_destruct(s32 **arg0) {
    s32 **var_s0;

    var_s0 = arg0;
    *var_s0 = &BulletEntity_vtable;
    EntityHandle_destruct((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    return;
}
