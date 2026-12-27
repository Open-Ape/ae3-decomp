#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721D38[];
extern char D_00721D60[];

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern void sdpr2Pair_turnAngle(s32 a, s32 b, s32 base, s32 *out, s32 *flip);
extern s32 sdpr2Pair_applyPan(s32 ch0, s32 ch1, s32 scale, s32 angle, s32 idx, s32 mode);

static inline s32 OutOfRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721D38, v);
        return -1;
    }
    if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721D60, v);
        return -1;
    }
    return 0;
}

s32 sdpr2Pair_setAngle(s32 id, s32 angle)
{
    SdPr2Slot *p;
    s32 out;
    s32 flip;

    if (OutOfRange(id, 0, 63) == -1)
        return OutOfRange(id, 0, 63);
    p = sdpr2_getSlot(id);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1 && p->unk8 == -1)
        return -1;
    flip = p->unkC;
    if (p->unk24 != 0)
        sdpr2Pair_turnAngle(angle, p->unk10, p->unk18, &out, &flip);
    else
        out = p->unk18;
    if (sdpr2Pair_applyPan(p->unk4, p->unk8, p->unk1C, out, p->unk24, flip) == -1)
        return sdpr2Pair_applyPan(p->unk4, p->unk8, p->unk1C, out, p->unk24, flip);
    p->unkC = flip;
    if (p->unk24 != 0)
        p->unk10 = angle;
    p->unk14 = angle;
    p->unk18 = out;
    return 0;
}
