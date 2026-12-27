#include "common.h"

typedef struct { s32 a, b, c, d, e; } Sdpr2Info;


extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern void *sdpr2_getSlot(s32);
extern s32 sdpr2_computeSpeakerGains(s32, s32, s32, s32, Sdpr2Info *);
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


static inline void ClearInfo(Sdpr2Info *q)
{
    q->a = 0;
    q->b = 0;
    q->c = 0;
    q->d = 0;
    q->e = 0;
}

s32 sdpr2Single_getSpeakerGains(s32 no, Sdpr2Info *out)
{
    s32 *p;

    if (ErrOutOfRange(no, 0, 63) == -1)
        return ErrOutOfRange(no, 0, 63);
    p = sdpr2_getSlot(no);
    if (p == NULL)
        return -1;
    if (p[1] == -1)
        return -1;
    ClearInfo(out);
    sdpr2_computeSpeakerGains(p[7], p[4], 0x80, 0, out);
    return 0;
}
