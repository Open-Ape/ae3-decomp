#include "common.h"

s32 func_002C3368(void);
u8 *func_002C36B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);

u8 *func_002C37F0(s32 a, s32 b, f32 x)
{
    s32 v = func_002C3368();
    if (v != 0)
        return func_002C36B0(v, a, b, 4, 30, 5, 0.0f, 0.0f, x, 5.0f);
    return 0;
}
