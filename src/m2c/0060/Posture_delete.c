#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Posture_vtable;

/* Destroys the base of the part that takes a transform and frees its memory; stands only in the table of the base class. */
void Posture_delete(M2C_UNK **arg0) {
    *arg0 = &Posture_vtable;
    operator_delete(arg0);
}
