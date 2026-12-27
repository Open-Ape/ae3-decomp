#include "common.h"

/* Returns the perspective matrix that brings points from camera coordinates into clip space. */
s32 I3dPreparedCamera_getViewToClip(s32 arg0) {
    return arg0 + 0x220;
}
