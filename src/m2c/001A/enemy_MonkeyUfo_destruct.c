#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyUfo.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK enemy_MonkeyRider_destruct();
M2C_UNK enemy_System_releaseAnimSequences();
M2C_UNK enemy_System_releaseClutSequences();
M2C_UNK enemy_MonkeyUfoLaser_destruct();
M2C_UNK EntityHandle_destruct();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK enemy_MonkeyUfo_MissileListener_vtable;
extern M2C_UNK hit_level_Process_vtable;
extern M2C_UNK enemy_MonkeyUfo_vtable;
extern M2C_UNK enemy_MonkeyUfo_ParalyzerListener_vtable;
extern M2C_UNK zak_ape_ufo_Process_vtable;

/* Deletes the model of the UFO, its monkey, its laser and the handles of its missile and paralyzer and gives back
 * animations and palettes. */
void enemy_MonkeyUfo_destruct(enemy_MonkeyUfo *self) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s1;
    void *var_s0;

    var_s0 = self;
    self->vtable = &enemy_MonkeyUfo_vtable;
    var_s1 = (s32)self->model;
    if (var_s1 == 0) {
        goto block_2;
    }
    Puppet_destruct(var_s1);
    operator_delete(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x70);
    if (temp_t7 == 0) {
        goto block_4;
    }
    enemy_System_releaseAnimSequences(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0x74);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    enemy_System_releaseClutSequences(temp_t7_2);
block_6:
    M2C_FIELD(var_s0, M2C_UNK **, 0x1990) = &enemy_MonkeyUfo_ParalyzerListener_vtable;
    EntityHandle_destruct((s32) (var_s0 + 0x1994));
    M2C_FIELD(var_s0, M2C_UNK **, 0x1980) = &enemy_MonkeyUfo_MissileListener_vtable;
    EntityHandle_destruct((s32) (var_s0 + 0x1984));
    enemy_MonkeyUfoLaser_destruct(var_s0 + 0xBC0);
    enemy_MonkeyRider_destruct(var_s0 + 0x8C0);
    ClutAnimation_destruct(var_s0 + 0x838);
    ClutAnimation_destruct(var_s0 + 0x7E0);
    EntityHandle_destruct((s32) (var_s0 + 0x6BC));
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &zak_ape_ufo_Process_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x634) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x674) = &hit_level_Process_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x604) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5B8) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x560) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4B0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x470) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x3E0) = &enemy_Action_vtable;
    return;
}
