#include "common.h"
#include "m2c_macros.h"

void Camera_addRequest(void *, void *);
s32 (***playerCamera_findInterface())(M2C_UNK);
s32 playerCamera_find();
extern M2C_UNK CameraRequest_vtable;
extern M2C_UNK D_00709580;

/* Sets the order number and enters the object into the list of requests of the player camera, so that an action can
 * move the view. */
void CameraRequest_construct_base(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 4) = &D_00709580;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &CameraRequest_vtable;
    Camera_addRequest(playerCamera_find(), arg0);
}
