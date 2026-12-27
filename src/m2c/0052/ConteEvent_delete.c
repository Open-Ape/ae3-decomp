#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ModelEvent_vtable;

/* Destructor of the event of a film shoot that also frees its memory. */
void ConteEvent_delete(M2C_UNK **arg0) {
    *arg0 = &ModelEvent_vtable;
    operator_delete(arg0);
}
