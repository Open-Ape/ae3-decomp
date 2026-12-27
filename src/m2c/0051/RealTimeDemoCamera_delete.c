#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK RealTimeDemoCamera_vtable;

/* Destroys the camera of a real-time demo and frees its memory; used when the demo is removed from the list of cameras. */
void RealTimeDemoCamera_delete(M2C_UNK **arg0) {
    *arg0 = &RealTimeDemoCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
