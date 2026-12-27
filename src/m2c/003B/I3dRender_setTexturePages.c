#include "common.h"
#include "m2c_macros.h"

s32 I3dRender_freeTextureMemory();

/* Tells the renderer which part of the video memory is for textures (first page and number of pages, 8 KB each) and
 * marks it as free. */
s32 I3dRender_setTexturePages(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x24) = arg1;
    M2C_FIELD(arg0, s32 *, 0x28) = arg2;
    I3dRender_freeTextureMemory(arg0);
    return 0;
}
