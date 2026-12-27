#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dRender_compactTextureMemory(void *, M2C_UNK, M2C_UNK);
M2C_UNK I3dRender_buildFrameChain(void *);
s32 i3d_flushDataCache();

/* Finishes the frame: sorts everything that was drawn and links it to one chain, ready to be sent. Result 9 means that
 * textures did not fit. */
s32 I3dRender_endFrame(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x70B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x70BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x70C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x70C4) = 0;
    i3d_flushDataCache();
    M2C_FIELD(arg0, s32 *, 0x70B4) = 0;
    I3dRender_compactTextureMemory(arg0, 1, 0x200);
    I3dRender_buildFrameChain(arg0);
    i3d_flushDataCache();
    return (M2C_FIELD(arg0, s32 *, 0x70B4) == 0) ? 0 : 9;
}
