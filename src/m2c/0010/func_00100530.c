#include "common.h"

extern s8 func_00100518(s8);

/* The byte comparison treats a slash as the end of a path component. */
s32 func_00100530(const s8 *a, const s8 *b)
{
    s32 result;
    for (;;) {
        s32 x = func_00100518(*a++);
        s32 y = func_00100518(*b++);
        if (x != y) {
            result = x - y;
            /* matching device: share the return after computing the difference. */
            asm("");
done:
            return result;
        }
        if (!func_00100518(*a)) {
            result = 0;
            goto done;
        }
        /* matching device: retain the unconditional loop back edge. */
        asm("");
    }
}
