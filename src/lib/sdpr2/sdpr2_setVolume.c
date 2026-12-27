#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721AE0[]; /* "SDPR2 LimitRange (Under) !! %d\n" */
extern char D_00721B00[]; /* "SDPR2 LimitRange (Over) !! %d\n" */
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(s32, s32);
} SdprFuncs;

typedef struct {
    SdprFuncs *funcs;
    u8 pad[0x28];
} SdprChannel;

extern SdprChannel D_00746218[];

static inline void LimitRange(s32 *v, s32 min, s32 max)
{
    if (*v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721AE0, *v);
        *v = min;
    } else if (*v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B00, *v);
        *v = max;
    }
}

static inline s32 ErrOutOfRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BD0, v);
        return -1;
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BF8, v);
        return -1;
    }
    return 0;
}

static inline s32 ErrNullFunc(void *p)
{
    if (p == 0) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721C20);
        return -1;
    }
    return 0;
}

#define ERR_CHECK(e) if ((e) == -1) return (e)

s32 sdpr2_setVolume(s32 ch, s32 val)
{
    SdprFuncs *f;

    ERR_CHECK(ErrOutOfRange(ch, 0, 0x3F));
    LimitRange(&val, 0, 0x80);
    f = D_00746218[ch].funcs;
    ERR_CHECK(ErrNullFunc(f));
    ERR_CHECK(ErrNullFunc(f->fn20));
    return f->fn20(ch, val);
}
