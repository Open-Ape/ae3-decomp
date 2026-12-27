#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern void *sdpr2_getSlot(s32);
extern s32 sdpr2Driver_stop(s32, s32);
extern char D_00721EA0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721EC8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */

/* Range check: reports a value outside [min, max] when debug output is on and returns -1, else 0. */
static inline s32 ErrOutOfRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721EA0, v);
        return -1;
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721EC8, v);
        return -1;
    }
    return 0;
}

s32 sdpr2Single_stop(s32 no, s32 arg1)
{
    s32 *p;

    if (ErrOutOfRange(no, 0, 63) == -1)
        return ErrOutOfRange(no, 0, 63);
    p = sdpr2_getSlot(no);
    if (p == NULL)
        return -1;
    if (p[1] == -1)
        return -1;
    if (sdpr2Driver_stop(p[1], arg1) == -1)
        return sdpr2Driver_stop(p[1], arg1);
    p[10] = 0;
    p[1] = -1;
    p[2] = -1;
    return 0;
}
