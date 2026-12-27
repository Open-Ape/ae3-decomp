#include "common.h"

s32 RenderContext_getCamera(s32);
s32 I3dPreparedCamera_getViewToWorld(s32);

/* Appends the axes for billboards of size 1 that face the camera of the context. No caller in the game. */
void dmaPacket_addCameraBillboardAxes(s32 arg0, s32 arg1) {
    dmaPacket_addBillboardAxes(arg0, I3dPreparedCamera_getViewToWorld(RenderContext_getCamera(arg1)));
}
