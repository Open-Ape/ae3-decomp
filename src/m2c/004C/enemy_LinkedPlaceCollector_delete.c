#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK boss_PlaceVisitor_vtable;

/* Restores the base visitor table and frees the visitor on deletion. */
void enemy_LinkedPlaceCollector_delete(M2C_UNK **arg0) {
    *arg0 = &boss_PlaceVisitor_vtable;
    operator_delete(arg0);
}
