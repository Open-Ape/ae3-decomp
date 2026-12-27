#include "common.h"

s32 mgsStatus_getTasks(void);
u8 *MGSDispUI_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);

/* Shows one texture of a named picture for five seconds, if the status display exists. */
u8 *MGSDispUI_show(s32 a, s32 b, f32 x)
{
    s32 v = mgsStatus_getTasks();
    if (v != 0)
        return MGSDispUI_create(v, a, b, 4, 30, 5, 0.0f, 0.0f, x, 5.0f);
    return 0;
}
