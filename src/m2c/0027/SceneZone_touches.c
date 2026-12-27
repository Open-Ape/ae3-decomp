#include "common.h"

s32 i3d_testOrientedBoxes(s32, s32, s32, s32);

/* Tells whether the turned boxes of two zones overlap; used to find the neighbors. */
s32 SceneZone_touches(s32 arg0, s32 arg1) {
    return i3d_testOrientedBoxes(arg0 + 0x60, arg0 + 0x20, arg1 + 0x60, arg1 + 0x20) != 0;
}
