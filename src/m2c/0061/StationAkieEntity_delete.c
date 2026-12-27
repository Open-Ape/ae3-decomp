#include "common.h"
#include "m2c_macros.h"
#include "game/entity/StationAkieEntity.h"

M2C_UNK Puppet_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK StationAkieEntity_vtable;

void StationAkieEntity_delete(StationAkieEntity *self) {
    M2C_UNK **temp_s0;

    self->vtable = &StationAkieEntity_vtable;
    temp_s0 = self->actor;
    if (temp_s0 != NULL) {
        Puppet_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
