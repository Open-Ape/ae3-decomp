#include "common.h"
extern void *D_0064943C;
s32 func_00284178(void);
s32 func_003BAAC0(void *, const s128 *, u32 *, f32);

s32 func_00384758(s128 arg0)
{
    /* matching device: keep the predicate in t7 across both return paths. */
    register s32 result asm("t7");
    s32 skip = func_00284178();
    result = 0;
    if (!skip) {
        /* matching device: use the return register for the range adjustment. */
        register s32 code asm("v0") = func_003BAAC0(*(void **)((u8 *)D_0064943C + 4), &arg0, 0, 10.0f) - 1;
        result = (u32)code < 2;
    }
    /* matching device: copy the predicate after the branch join. */
    __asm__("" : "+r"(result));
    return result;
}
