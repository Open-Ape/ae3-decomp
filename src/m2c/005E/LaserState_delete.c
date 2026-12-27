#include "common.h"
#include "m2c_macros.h"
#include "game/objects/LaserState.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK LaserState_vtable;

void LaserState_delete(LaserState *self) {
    self->vtable = &LaserState_vtable;
    M2C_FIELD(self->actor, s32 *, 0x1A0) = 0;
    EntityState_destruct_base(self);
    operator_delete(self);
}
