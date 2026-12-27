#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721AE0[]; /* "SDPR2 LimitRange (Under) !! %d\n" */
extern char D_00721B00[]; /* "SDPR2 LimitRange (Over) !! %d\n" */
extern s32 D_00746D18;

/* The library's range check, inlined at every use: reports a value outside [min, max] when debug output is on
   (sdpr2_getDebugOutput() == 1) and returns it unchanged. */
static inline s32 LimitRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721AE0, v);
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B00, v);
    }
    return v;
}

void sdpr2_setSurround(s32 x)
{
    D_00746D18 = LimitRange(x, 0, 1);
}
