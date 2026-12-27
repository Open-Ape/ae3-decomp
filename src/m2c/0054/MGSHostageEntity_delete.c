#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSHostageEntity.h"

M2C_UNK EffectHandle_remove();
M2C_UNK Puppet_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSHostageEntity_vtable;

void MGSHostageEntity_delete(MGSHostageEntity *self) {
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;

    var_s1 = self;
    self->vtable = &MGSHostageEntity_vtable;
    var_s0 = self->model;
    if (var_s0 == NULL) {
        goto block_2;
    }
    Puppet_destruct(var_s0);
    operator_delete(var_s0);
block_2:
    EffectHandle_remove((u8 *)var_s1 + 0xA0);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete(var_s1);
    return;
}
