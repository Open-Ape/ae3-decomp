#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK boss_PlaceVisitor_vtable;

/* Destroys the visitor that collects the places for new guards and frees its memory. */
void MGSGeneratorPlaceVisitor_delete(M2C_UNK **arg0) {
    *arg0 = &boss_PlaceVisitor_vtable;
    operator_delete(arg0);
}
