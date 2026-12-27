#include "common.h"
extern void *D_0064943C;
s32 screen_isPictureDropped(void);
s32 I3dPreparedCamera_testSphere(void *, const s128 *, u32 *, f32);

/* Is a point, with 10 units around it, in the picture of the camera? Always no while the picture of this frame is
 * dropped. */
s32 trapRender_isVisible(s128 arg0)
{
    /* matching device: keep the predicate in t7 across both return paths. */
    register s32 result asm("t7");
    s32 skip = screen_isPictureDropped();
    result = 0;
    if (!skip) {
        /* matching device: use the return register for the range adjustment. */
        register s32 code asm("v0") = I3dPreparedCamera_testSphere(*(void **)((u8 *)D_0064943C + 4), &arg0, 0, 10.0f) - 1;
        result = (u32)code < 2;
    }
    /* matching device: copy the predicate after the branch join. */
    __asm__("" : "+r"(result));
    return result;
}
