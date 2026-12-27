#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK PlayerCameraBase_vtable;

/* Destroys the camera and frees its memory. */
void PlayerCamera_delete(M2C_UNK **arg0) {
    *arg0 = &PlayerCameraBase_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
