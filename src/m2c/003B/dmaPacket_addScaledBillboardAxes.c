#include "common.h"
#include "m2c_macros.h"

int RenderContext_getCamera(void *);
void *I3dPreparedCamera_getViewToWorld(s32);
void I3dMatrix_copy(void *, void *);
M2C_UNK I3dVector_scale(void *, void *, f32);
M2C_UNK dmaPacket_addBillboardAxes(s32, void *);

/* Appends the axes for billboards of the given width and height that face the camera of the context. */
void * dmaPacket_addScaledBillboardAxes(s32 arg0, void *arg1, f32 fparg0, f32 fparg1) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    I3dMatrix_copy(workspace, I3dPreparedCamera_getViewToWorld(RenderContext_getCamera(arg1)));
    I3dVector_scale(workspace, workspace, fparg0);
    I3dVector_scale(workspace + 0x10, workspace + 0x10, fparg1);
    return dmaPacket_addBillboardAxes(arg0, workspace);
}
