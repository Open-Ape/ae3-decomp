#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequestList_remove(void *, void *);

/* Takes a request out of the list of a camera after telling it to restore the settings; called when the request ends. */
void Camera_removeRequest(void *arg0, void *arg1) {
    CameraRequestList_remove(M2C_FIELD(arg0, s32 *, 0x90), arg1);
}
