#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK enemy_System_releaseAnimSequences();
M2C_UNK enemy_System_releaseClutSequences();
M2C_UNK enemyPoints_releaseAreaTriangles();
M2C_UNK EntityHandle_destruct();
M2C_UNK EnemyDebris_destruct();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK enemy_Thief_vtable;
extern M2C_UNK zak_dro_Process_vtable;

/* Releases the puppet, animation references, navigation list and embedded objects during Thief base teardown. */
void enemy_Thief_destruct_base(enemy_Thief *self) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;
    void *var_s0;
    void *var_s1;

    var_s0 = self;
    self->vtable = &enemy_Thief_vtable;
    var_s1 = self->body;
    if (var_s1 == NULL) {
        goto block_2;
    }
    Puppet_destruct(var_s1);
    operator_delete(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0xA0);
    if (temp_t7 == 0) {
        goto block_4;
    }
    enemy_System_releaseAnimSequences(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0xA4);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    enemy_System_releaseClutSequences(temp_t7_2);
block_6:
    temp_t7_3 = M2C_FIELD(var_s0, s32 *, 0x390);
    if (temp_t7_3 == 0) {
        goto block_8;
    }
    enemyPoints_releaseAreaTriangles(temp_t7_3);
block_8:
    ClutAnimation_destruct(var_s0 + 0x888);
    ClutAnimation_destruct(var_s0 + 0x830);
    EntityHandle_destruct(var_s0 + 0x6F4);
    M2C_FIELD(var_s0, M2C_UNK **, 0x688) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x620) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5E4) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x598) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4F0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4B0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x420) = &enemy_Action_vtable;
    EnemyDebris_destruct(var_s0 + 0x1C);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &zak_dro_Process_vtable;
    return;
}
