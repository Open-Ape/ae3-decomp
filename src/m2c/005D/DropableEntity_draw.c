#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DropableEntity.h"

M2C_UNK drawDebugTextAt();
s32 isDebugDisplayOn();
extern M2C_UNK D_00718028;

void DropableEntity_draw(DropableEntity *self) {
    if (isDebugDisplayOn() != 0) {
        drawDebugTextAt(self->position, &D_00718028, &self->name.lo);
    }
}
