#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK DemoLauncherCamera_vtable;

/* Destroys and frees the camera of a demo; the camera list calls it when the demo is over. */
void DemoLauncherCamera_delete(M2C_UNK **arg0) {
    *arg0 = &DemoLauncherCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
