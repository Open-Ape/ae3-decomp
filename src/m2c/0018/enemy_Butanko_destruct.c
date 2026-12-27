#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Butanko.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK enemy_System_releaseAnimSequences();
M2C_UNK enemy_System_releaseClutSequences();
M2C_UNK enemy_Shield_destruct();
M2C_UNK EntityHandle_destruct();
M2C_UNK EnemyDebris_destruct();
M2C_UNK ClutBlender_destruct();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK enemy_Butanko_vtable;
extern M2C_UNK zak_btk_Process_vtable;

/* Deletes the model of the Butanko robot, gives back its animations and palettes and destroys its shield, debris and
 * handles. */
void enemy_Butanko_destruct(enemy_Butanko *self) {
    s32 temp_t7;
    s32 temp_t7_2;
    void *var_s0;
    void *var_s1;

    var_s0 = self;
    self->vtable = &enemy_Butanko_vtable;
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
    EnemyDebris_destruct(var_s0 + 0xD90);
    ClutBlender_destruct(var_s0 + 0xD40);
    ClutAnimation_destruct(var_s0 + 0xCE8);
    ClutAnimation_destruct(var_s0 + 0xC90);
    enemy_Shield_destruct(var_s0 + 0x8B0);
    EntityHandle_destruct(var_s0 + 0x774);
    M2C_FIELD(var_s0, M2C_UNK **, 0x708) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x6A0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x650) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x614) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5C8) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x520) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4E0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x450) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &zak_btk_Process_vtable;
    return;
}
