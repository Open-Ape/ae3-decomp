#include "common.h"

extern s32 I3dMotionData_checkMagic(void *a);

/* Returns how many tracks, one for each moved node, a motion file has, or -1 if it is no motion file. */
s32 I3dMotionData_getTrackCount(void *a)
{
    if (I3dMotionData_checkMagic(a) != 0) {
        return -1;
    }
    return *(u16 *)((u8 *)a + 0x14);
}
