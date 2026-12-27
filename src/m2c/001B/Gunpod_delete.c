#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Gunpod.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK enemy_System_releaseAnimSequences();
M2C_UNK enemy_System_releaseClutSequences();
M2C_UNK EntityHandle_destruct();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK Gunpod_vtable;
extern M2C_UNK gunpod_Process_vtable;

/* Destroys the elephant's gun and gives its memory back. */
void Gunpod_delete(Gunpod *self) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 temp_t7;
    s32 temp_t7_2;

    var_s1 = self;
    self->vtable = &Gunpod_vtable;
    var_s0 = (M2C_UNK **)self->model;
    if (var_s0 == NULL) {
        goto block_2;
    }
    Puppet_destruct(var_s0);
    operator_delete(var_s0);
block_2:
    temp_t7 = M2C_FIELD(var_s1, s32 *, 0x14);
    if (temp_t7 == 0) {
        goto block_4;
    }
    enemy_System_releaseAnimSequences(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s1, s32 *, 0x18);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    enemy_System_releaseClutSequences(temp_t7_2);
block_6:
    ClutAnimation_destruct((u8 *)var_s1 + 0x4D0);
    EntityHandle_destruct((u8 *)var_s1 + 0x3D8);
    M2C_FIELD(var_s1, M2C_UNK **, 0x3A4) = &enemy_Action_vtable;
    M2C_FIELD(var_s1, M2C_UNK **, 0x380) = &enemy_Action_vtable;
    M2C_FIELD(var_s1, M2C_UNK **, 0x34C) = &enemy_Action_vtable;
    M2C_FIELD(var_s1, M2C_UNK **, 0x2B0) = &enemy_Action_vtable;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &gunpod_Process_vtable;
    operator_delete(var_s1);
    return;
}
