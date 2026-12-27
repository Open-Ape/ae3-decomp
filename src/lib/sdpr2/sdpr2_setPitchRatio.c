#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721B20[];
extern char D_00721B48[];
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0x18];
    s32 (*fn)(s32, f32);
} SdPr2Ops;

/* 0x2C-byte per-port entry; only the ops pointer is used here. */
typedef struct {
    SdPr2Ops *ops;
    u8 pad[0x28];
} SdPr2Port;

extern SdPr2Port D_00746218[];

/* Error check: -1 (with a debug message) if v is outside [min, max], else 0. */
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

static inline f32 LimitRange(f32 v, f32 min, f32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B20, v);
        return min;
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B48, v);
        return max;
    }
    return v;
}

/* -1 (with a debug message) if a function/table pointer is missing, else 0. */
static inline s32 NullCheck(void *p)
{
    if (p == NULL) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721C20);
        return -1;
    }
    return 0;
}

s32 sdpr2_setPitchRatio(s32 port, f32 value)
{
    SdPr2Ops *ops;

    if (OutOfRange(port, 0, 63) == -1)
        return OutOfRange(port, 0, 63);
    value = LimitRange(value, 0.0f, 2.0f);
    ops = D_00746218[port].ops;
    if (NullCheck(ops) == -1)
        return NullCheck(ops);
    if (NullCheck(ops->fn) == -1)
        return NullCheck(ops->fn);
    return ops->fn(port, value);
}
