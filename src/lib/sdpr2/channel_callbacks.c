#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad00[0x18];
    void *fn18;
    u8 pad1c[0x10];
    s32 (*fn2c)(s32, s32);
    u8 pad30[8];
    s32 (*fn38)(s32);
    s32 (*fn3c)(s32, s32);
    s32 (*fn40)(s32, s32, s32);
} SdPr2Ops;

typedef struct {
    SdPr2Ops *ops;
    u8 pad04[0x1c];
    s32 value;
    u8 pad24[8];
} SdPr2Channel;

extern SdPr2Channel D_00746218[];
extern SdPr2Ops *D_0069C0B8[];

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


s32 sdpr2_getSpeakerGains(s32 slot, s32 value)
{
    SdPr2Ops *ops;

    if (OutOfRange(slot, 0, 63) == -1)
        return OutOfRange(slot, 0, 63);
    ops = D_00746218[slot].ops;
    if (CheckFunc(ops) == -1)
        return CheckFunc(ops);
    if (CheckFunc(ops->fn2c) == -1)
        return CheckFunc(ops->fn2c);
    return ops->fn2c(slot, value);
}

s32 sdpr2_callModuleOneArgument(s32 slot, s32 a)
{
    SdPr2Ops *ops;

    if (OutOfRange(slot, 0, 7) == -1)
        return OutOfRange(slot, 0, 7);
    ops = D_0069C0B8[slot];
    if (CheckFunc(ops) == -1)
        return CheckFunc(ops);
    if (CheckFunc(ops->fn38) == -1)
        return CheckFunc(ops->fn38);
    return ops->fn38(a);
}

s32 sdpr2_callModuleTwoArguments(s32 slot, s32 a, s32 b)
{
    SdPr2Ops *ops;

    if (OutOfRange(slot, 0, 7) == -1)
        return OutOfRange(slot, 0, 7);
    ops = D_0069C0B8[slot];
    if (CheckFunc(ops) == -1)
        return CheckFunc(ops);
    if (CheckFunc(ops->fn3c) == -1)
        return CheckFunc(ops->fn3c);
    return ops->fn3c(a, b);
}

s32 sdpr2_callModuleThreeArguments(s32 slot, s32 a, s32 b, s32 c)
{
    SdPr2Ops *ops;

    if (OutOfRange(slot, 0, 7) == -1)
        return OutOfRange(slot, 0, 7);
    ops = D_0069C0B8[slot];
    if (CheckFunc(ops) == -1)
        return CheckFunc(ops);
    if (CheckFunc(ops->fn40) == -1)
        return CheckFunc(ops->fn40);
    return ops->fn40(a, b, c);
}

f32 sdpr2_getPitchRatio(s32 slot)
{
    SdPr2Ops *ops;

    if (OutOfRange(slot, 0, 63) == -1)
        return OutOfRange(slot, 0, 63);
    ops = D_00746218[slot].ops;
    if (CheckFunc(ops) == -1)
        return CheckFunc(ops);
    if (CheckFunc(ops->fn18) == -1)
        return CheckFunc(ops->fn18);
    return (f32)D_00746218[slot].value / 4096.0f;
}
