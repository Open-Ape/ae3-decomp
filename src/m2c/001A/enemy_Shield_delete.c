#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Shield.h"

M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;
extern M2C_UNK enemy_Shield_vtable;
extern M2C_UNK shield_Process_vtable;

/* Tears down the shield and its optional puppet before freeing the shield itself. */
void enemy_Shield_delete(enemy_Shield *self) {
    void *var_s0;
    void *var_s1;

    var_s0 = self;
    self->vtable = &enemy_Shield_vtable;
    var_s1 = self->base_second;
    if (var_s1 == NULL) {
        goto block_2;
    }
    Puppet_destruct(var_s1);
    operator_delete(var_s1);
block_2:
    M2C_FIELD(var_s0, M2C_UNK **, 0x38C) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x35C) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0x310) = &enemy_Action_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &shield_Process_vtable;
    operator_delete(var_s0);
    return;
}
