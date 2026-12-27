#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ModelEvent_vtable;

/* Destroys and frees the placeholder of a missing real-time demo. */
void StrDemoPlaceholder_delete(M2C_UNK **arg0) {
    *arg0 = &ModelEvent_vtable;
    operator_delete(arg0);
}
