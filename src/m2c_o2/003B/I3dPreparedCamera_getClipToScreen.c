#include "common.h"

/* Returns the matrix that brings points from clip space to the screen coordinates of the GS. */
s32 I3dPreparedCamera_getClipToScreen(s32 arg0) {
    return arg0 + 0x2A0;
}
