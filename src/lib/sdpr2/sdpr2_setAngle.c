#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721B68[]; /* "SDPR2 RoundRange (Under) !! %d\n" */
extern char D_00721B88[]; /* "SDPR2 RoundRange (Processed) !! %d\n" */
extern char D_00721BB0[]; /* "SDPR2 RoundRange (Over) !! %d\n" */
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0x1C];
    s32 (*fn1C)(s32, s32);
} SdPr2Funcs;

typedef struct {
    SdPr2Funcs *funcs;
    u8 pad[0x28];
} SdPr2Slot;

extern SdPr2Slot D_00746218[];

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

static inline s32 CheckFunc(void *p)
{
    if (p == 0) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721C20);
        return -1;
    }
    return 0;
}

static inline s32 Wrap(s32 v, s32 m)
{
    return v % m;
}

static inline s32 RoundRange(s32 v, s32 min, s32 max)
{
    s32 r;

    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B68, v);
        r = v % max + max;
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B88, r);
        return r;
    } else if (v >= max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BB0, v);
        r = v % max;
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B88, r);
        return r;
    }
    return v;
}

s32 sdpr2_setAngle(s32 ch, s32 angle)
{
    SdPr2Funcs *f;

    if (OutOfRange(ch, 0, 63) == -1)
        return OutOfRange(ch, 0, 63);
    angle = RoundRange(angle, 0, 360);
    f = D_00746218[ch].funcs;
    if (CheckFunc(f) == -1)
        return CheckFunc(f);
    if (CheckFunc(f->fn1C) == -1)
        return CheckFunc(f->fn1C);
    return f->fn1C(ch, angle);
}
