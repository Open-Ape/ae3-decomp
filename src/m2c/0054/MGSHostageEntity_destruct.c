#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSHostageEntity.h"

M2C_UNK EffectHandle_remove(void *);
M2C_UNK Puppet_destruct(M2C_UNK **);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSHostageEntity_vtable;

void MGSHostageEntity_destruct(MGSHostageEntity *self) {
    M2C_UNK **temp_s0;

    self->vtable = &MGSHostageEntity_vtable;
    temp_s0 = self->model;
    if (temp_s0 != NULL) {
        Puppet_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    EffectHandle_remove(&self->effect.id);
    self->vtable = &Entity_vtable;
}
