#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK WatchedTarget_vtable;

/* Destroys the point that the camera of a pole looks at and frees its memory. */
void BarCameraTarget_delete(M2C_UNK **arg0) {
    *arg0 = &WatchedTarget_vtable;
    operator_delete(arg0);
}
