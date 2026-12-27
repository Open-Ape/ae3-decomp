#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK WatchedTarget_vtable;

/* Destroys and frees a camera target that does nothing. */
void NullCameraTarget_delete(M2C_UNK **arg0) {
    *arg0 = &WatchedTarget_vtable;
    operator_delete(arg0);
}
