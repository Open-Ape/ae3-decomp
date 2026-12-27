#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK CameraRequestList_destruct(M2C_UNK **);
extern M2C_UNK Camera_vtable;

/* Deletes the list of requests of a camera and frees the camera. */
void Camera_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &Camera_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x90);
    if (temp_s0 != NULL) {
        CameraRequestList_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    operator_delete(arg0);
}
