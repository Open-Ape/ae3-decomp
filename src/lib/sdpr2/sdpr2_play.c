#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721AE0[]; /* "SDPR2 LimitRange (Under) !! %d\n" */
extern char D_00721B00[]; /* "SDPR2 LimitRange (Over) !! %d\n" */
extern char D_00721B68[];
extern char D_00721B88[];
extern char D_00721BB0[];
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    s32 (*create)(s32, s32, s32, s32, s32, s32);
} SdPr2Ops;

typedef struct {
    SdPr2Ops *ops;
    u8 pad[0x28];
} SdPr2Port;

extern SdPr2Ops *D_0069C0B8[];
extern SdPr2Port D_00746218[];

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

static inline s32 NullCheck(void *p)
{
    if (p == NULL) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721C20);
        return -1;
    }
    return 0;
}

s32 sdpr2_play(s32 type, s32 a, s32 b, s32 c, s32 d, s32 angle, s32 e)
{
    SdPr2Ops *ops;
    s32 port;

    if (OutOfRange(type, 0, 7) == -1)
        return OutOfRange(type, 0, 7);
    a = LimitRange(a, 0, 0xFFFF);
    b = LimitRange(b, 0, 0x7F);
    c = LimitRange(c, 0, 0x1FFFF);
    d = LimitRange(d, 0, 0x80);
    angle = RoundRange(angle, 0, 360);
    e = LimitRange(e, 0, 0x80);
    ops = D_0069C0B8[type];
    if (NullCheck(ops) == -1)
        return NullCheck(ops);
    if (NullCheck(ops->create) == -1)
        return NullCheck(ops->create);
    port = ops->create(a, b, c, d, angle, e);
    if (OutOfRange(port, 0, 63) == -1)
        return OutOfRange(port, 0, 63);
    D_00746218[port].ops = ops;
    return port;
}
