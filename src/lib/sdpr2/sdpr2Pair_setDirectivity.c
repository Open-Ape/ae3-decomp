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
    u8 pad[0x18 - 0x10];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Pair_applyPan(s32, s32, s32, s32, s32, s32);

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

s32 sdpr2Pair_setDirectivity(s32 id, s32 val)
{
    SdPr2Slot *p;

    if (OutOfRange(id, 0, 63) == -1)
        return OutOfRange(id, 0, 63);
    p = sdpr2_getSlot(id);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1 && p->unk8 == -1)
        return -1;
    if (sdpr2Pair_applyPan(p->unk4, p->unk8, p->unk1C, p->unk18, val, p->unkC) == -1)
        return sdpr2Pair_applyPan(p->unk4, p->unk8, p->unk1C, p->unk18, val, p->unkC);
    p->unk24 = val;
    return 0;
}
