#include "common.h"

s32 I3dRender_allocateFromTop(void *p, s32 kind);
s32 RenderContext_initialize(void *obj, void *p);
s32 DrawQueue_addSubQueue(s32 a, s32 key, s32 c);

/* Makes a drawing context for this frame; the number decides in which order the contexts are drawn. */
void *I3dRender_createContext(s32 *p, f32 z)
{
    u8 *obj = (u8 *)I3dRender_allocateFromTop(p, 0xE6);
    s32 bits;
    RenderContext_initialize(obj, p);
    bits = *(s32 *)&z;
    DrawQueue_addSubQueue(*p, bits ^ ((bits >> 31) | 0x80000000), *(s32 *)(obj + 0x81C));
    return obj;
}
