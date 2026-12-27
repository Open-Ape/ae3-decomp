#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK WatchedTarget_vtable;

/* Destroys the fixed point that a range camera looks at and frees its memory. */
void RangeCameraTarget_delete(M2C_UNK **arg0) {
    *arg0 = &WatchedTarget_vtable;
    operator_delete(arg0);
}
