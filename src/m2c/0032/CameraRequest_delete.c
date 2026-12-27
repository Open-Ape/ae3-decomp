#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s64))(M2C_UNK);
//
//
//
s32 (***playerCamera_findInterface())(M2C_UNK);
extern M2C_UNK CameraRequest_vtable;

s32 playerCamera_find();
void Camera_removeRequest();
void operator_delete();
static inline __attribute__((always_inline)) void destroy(void **arg0, int release) {
    *arg0 = &CameraRequest_vtable;
    if (playerCamera_find() != 0) {
        Camera_removeRequest(playerCamera_find(), arg0);
    }
    if (release)
        operator_delete(arg0);
}

/* Takes the request out of the list of the player camera, if that camera still exists. */
void CameraRequest_destruct_base(void **arg0) {
    destroy(arg0, 0);
}

/* Takes the request out of the list of the player camera, if that camera still exists. */
void CameraRequest_destruct(void **arg0) {
    destroy(arg0, 0);
}

/* Removes the request if the player camera still exists and frees the request in either case. */
void CameraRequest_delete(void **arg0) {
    destroy(arg0, 1);
}
