#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequestList_findActive(s32);

/* First request in the camera's list that is active, or 0; the player's camera lets it change its settings each frame. */
void * Camera_getActiveRequest(void *arg0) {
    return CameraRequestList_findActive(M2C_FIELD(arg0, s32 *, 0x90));
}
