#include "common.h"
#include "m2c_macros.h"

void CameraRequestList_insert(s32, void *);

/* Enters a request into the list of a camera, ordered by priority; a request can change the settings of the camera. */
void Camera_addRequest(void *arg0, void *link) {
    CameraRequestList_insert(M2C_FIELD(arg0, s32 *, 0x90), link);
}
