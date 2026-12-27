#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721EA0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721EC8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2_nearestAngle(s32, s32);
extern s32 sdpr2Single_applyPan(s32, s32, s32);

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

s32 sdpr2Single_setAngle(s32 no, s32 val)
{
    SdPr2Slot *p;
    s32 t;

    if (ErrOutOfRange(no, 0, 63) == -1)
        return ErrOutOfRange(no, 0, 63);
    p = sdpr2_getSlot(no);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1)
        return -1;
    t = sdpr2_nearestAngle(val, p->unk18);
    if (sdpr2Single_applyPan(p->unk4, p->unk1C, t) == -1)
        return sdpr2Single_applyPan(p->unk4, p->unk1C, t);
    p->unk10 = val;
    p->unk14 = val;
    p->unk18 = t;
    return 0;
}
