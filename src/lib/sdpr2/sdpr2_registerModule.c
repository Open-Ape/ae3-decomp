#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */

typedef s32 (*SdPr2Callback)(s32, s32);

extern SdPr2Callback D_0069C0B8[];

static inline s32 OutOfRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BD0, v);
        return -1;
    }
    if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BF8, v);
        return -1;
    }
    return 0;
}

s32 sdpr2_registerModule(s32 i, SdPr2Callback func)
{
    if (OutOfRange(i, 0, 7) == -1)
        return OutOfRange(i, 0, 7);
    if (D_0069C0B8[i] != NULL)
        return -1;
    D_0069C0B8[i] = func;
    return 0;
}
