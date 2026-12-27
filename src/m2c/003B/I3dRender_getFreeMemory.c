#include "common.h"

typedef struct { u32 pad[5]; u32 a; u32 b; } S3C60;
/* Returns how many bytes are left in the packet memory of this frame; models are not drawn if it is less than 256 KB. */
s32 I3dRender_getFreeMemory(S3C60 *arg0) {
    u32 a = arg0->b;
    u32 b = arg0->a;
    a = (a << 4) >> 4;
    b = (b << 4) >> 4;
    {
    s32 v = a - b;
    return (v < 0) ? 0 : v;
    }
}
