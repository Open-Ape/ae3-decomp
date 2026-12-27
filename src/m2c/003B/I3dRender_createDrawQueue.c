#include "common.h"

void *I3dRender_allocateFromTop(s32, s32);
s32 DrawQueue_initialize(void *, s32, s32, s32, s32);

/* Makes an empty queue of packets in the memory of this frame; the arguments choose how it is sorted when the chain is
 * built. */
void *I3dRender_createDrawQueue(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *p = I3dRender_allocateFromTop(arg0, 3);
    DrawQueue_initialize(p, arg0, arg1, arg2, arg3);
    return p;
}
