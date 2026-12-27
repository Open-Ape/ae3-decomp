#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/ShieldRobot.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK enemy_System_releaseAnimSequences();
M2C_UNK enemy_System_releaseClutSequences();
M2C_UNK EntityHandle_destruct();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
void enemy_Shield_destruct();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK ShieldRobot_vtable;
extern M2C_UNK zak_shi_Process_vtable;

/* Releases the puppet, shield, resources and embedded components when destroying the ShieldRobot base subobject. */
void ShieldRobot_destruct_base(ShieldRobot *self) {
    s32 temp_t7;
    s32 temp_t7_2;
    void *var_s0;
    void *var_s1;

    var_s0 = self;
    self->vtable = &ShieldRobot_vtable;
    var_s1 = self->model;
    if (var_s1 == NULL) {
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
    enemy_Shield_destruct(var_s0 + 0x8F0);
    ClutAnimation_destruct(var_s0 + 0x880);
    EntityHandle_destruct(var_s0 + 0x68C);
    M2C_FIELD(var_s0, M2C_UNK **, 0x634) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x614) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5E8) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x580) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x54C) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x500) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x470) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x3E0) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &zak_shi_Process_vtable;
    return;
}
