#include "common.h"

s32 I3dRender_getWritePointer();

/* Returns the place where the caller may write data for the graphics chip, on a border of 128 bytes; I3dRender_endData
 * closes it. */
u32 I3dRender_beginData(char *arg0) {
    return (u32) (((I3dRender_getWritePointer(arg0) + 0x7F) & ~0x7F) * 0x10) >> 4;
}
