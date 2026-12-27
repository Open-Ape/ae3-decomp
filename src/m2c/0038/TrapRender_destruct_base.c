#include "common.h"
#include "m2c_macros.h"
#include "game/objects/TrapRender.h"

M2C_UNK operator_delete(M2C_UNK *);
extern M2C_UNK SceneProcess_vtable;
extern M2C_UNK TrapRender_vtable;

/* Frees the list of the process that draws the ropes; this copy is not used. */
void TrapRender_destruct_base(TrapRender *self) {
    M2C_UNK *temp_t6;

    self->vtable = &TrapRender_vtable;
    temp_t6 = (M2C_UNK *)self->unknown_4;
    if (temp_t6 != NULL) {
        operator_delete(temp_t6);
    }
    self->vtable = &SceneProcess_vtable;
}
