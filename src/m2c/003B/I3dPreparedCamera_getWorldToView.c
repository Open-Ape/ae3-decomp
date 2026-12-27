#include "common.h"

/* Returns the matrix that brings world points into camera coordinates. */
s32 I3dPreparedCamera_getWorldToView(s32 arg0) {
    return arg0 + 0xe0;
}
