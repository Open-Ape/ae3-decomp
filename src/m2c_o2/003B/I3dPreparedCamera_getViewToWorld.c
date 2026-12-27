#include "common.h"

/* Returns the matrix of the camera in the world, with its directions and its position; used to turn billboards. */
s32 I3dPreparedCamera_getViewToWorld(s32 arg0) {
    return arg0 + 0x3A0;
}
