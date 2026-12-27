#include "common.h"
#include "m2c_macros.h"
#include "game/objects/TrapRender.h"

M2C_UNK operator_delete(M2C_UNK *);
extern M2C_UNK SceneProcess_vtable;
extern M2C_UNK TrapRender_vtable;

/* Destructor of the process that draws the ropes which also frees the object; the only object is static and does not
 * need it. */
void TrapRender_delete(TrapRender *self) {
    M2C_UNK *temp_t6;

    self->vtable = &TrapRender_vtable;
    temp_t6 = (M2C_UNK *)self->unknown_4;
    if (temp_t6 != NULL) {
        operator_delete(temp_t6);
    }
    self->vtable = &SceneProcess_vtable;
    operator_delete(self);
}
