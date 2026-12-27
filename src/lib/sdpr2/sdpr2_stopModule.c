#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721AE0[]; /* "SDPR2 LimitRange (Under) !! %d\n" */
extern char D_00721B00[]; /* "SDPR2 LimitRange (Over) !! %d\n" */
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0xC];
    s32 (*func)(s32);
} SdPr2Module;

extern SdPr2Module *D_0069C0B8[8];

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

static inline s32 LimitRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721AE0, v);
        return min;
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B00, v);
        return max;
    }
    return v;
}

static inline s32 NullCheck(void *p)
{
    if (p == NULL) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721C20);
        return -1;
    }
    return 0;
}

s32 sdpr2_stopModule(s32 module, s32 value)
{
    SdPr2Module *m;

    if (OutOfRange(module, 0, 7) == -1)
        return OutOfRange(module, 0, 7);
    value = LimitRange(value, 0, 1);
    m = D_0069C0B8[module];
    if (NullCheck(m) == -1)
        return NullCheck(m);
    if (NullCheck(m->func) == -1)
        return NullCheck(m->func);
    return m->func(value);
}
