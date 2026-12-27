#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721AE0[]; /* "SDPR2 LimitRange (Under) !! %d\n" */
extern char D_00721B00[]; /* "SDPR2 LimitRange (Over) !! %d\n" */
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0x28];
    s32 (*callback)(s32, s32);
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


/* Clamping variant: reports and clamps v to [min, max]. Written with returns (not a result
   variable) so the value keeps a single register from entry to the call, like retail. */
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

s32 sdpr2_setReverb(s32 port, s32 value)
{
    SdPr2Ops *ops;

    if (OutOfRange(port, 0, 63) == -1)
        return OutOfRange(port, 0, 63);
    value = LimitRange(value, 0, 1);
    ops = D_00746218[port].ops;
    if (NullCheck(ops) == -1)
        return NullCheck(ops);
    if (NullCheck(ops->callback) == -1)
        return NullCheck(ops->callback);
    return ops->callback(port, value);
}
