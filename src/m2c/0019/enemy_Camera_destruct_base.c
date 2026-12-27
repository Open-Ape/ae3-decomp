#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Camera.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK enemy_System_releaseAnimSequences();
M2C_UNK enemy_System_releaseClutSequences();
M2C_UNK EntityHandle_destruct();
M2C_UNK EnemyDebris_destruct();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK enemy_Camera_vtable;
extern M2C_UNK zak_kiz_Process_vtable;

/* Releases the puppet, animation resources, debris and entity references when destroying the camera enemy as a base
 * subobject. */
void enemy_Camera_destruct_base(enemy_Camera *self) {
    s32 temp_t7;
    s32 temp_t7_2;
    void *var_s0;
    void *var_s1;

    var_s0 = self;
    self->vtable = &enemy_Camera_vtable;
    var_s1 = self->body;
    if (var_s1 == NULL) {
        goto block_2;
    }
    Puppet_destruct(var_s1);
    operator_delete(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x90);
    if (temp_t7 == 0) {
        goto block_4;
    }
    enemy_System_releaseAnimSequences(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0x94);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    enemy_System_releaseClutSequences(temp_t7_2);
block_6:
    EnemyDebris_destruct(var_s0 + 0x9A0);
    ClutAnimation_destruct(var_s0 + 0x918);
    ClutAnimation_destruct(var_s0 + 0x8C0);
    EntityHandle_destruct(var_s0 + 0x760);
    EntityHandle_destruct(var_s0 + 0x758);
    M2C_FIELD(var_s0, M2C_UNK **, 0x5F4) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5C4) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x578) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4D0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x490) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x400) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &zak_kiz_Process_vtable;
    return;
}
