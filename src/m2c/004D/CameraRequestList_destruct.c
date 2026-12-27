#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();
void CameraRequestList_clear();

/* Frees all nodes of the list of requests of a camera, not the requests. */
void CameraRequestList_destruct(M2C_UNK **arg0) {
    CameraRequestList_clear(arg0);
    free(*arg0);
}
