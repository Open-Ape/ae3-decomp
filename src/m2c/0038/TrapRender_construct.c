#include "common.h"
#include "m2c_macros.h"
#include "game/objects/TrapRender.h"

M2C_UNK trapRender_buildCylinder();
M2C_UNK *operator_new(M2C_UNK);
extern M2C_UNK TrapRender_vtable;

/* Makes the process that draws the ropes, with an empty list for 16 objects, and calculates the round piece for drawing. */
void TrapRender_construct(TrapRender *self) {
    M2C_UNK *temp_v0;

    self->vtable = &TrapRender_vtable;
    temp_v0 = operator_new(0x44);
    *(M2C_UNK **)&self->unknown_4 = temp_v0;
    *temp_v0 = NULL;
    trapRender_buildCylinder();
}
