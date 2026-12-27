#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721D38[];
extern char D_00721D60[];
extern s32 D_0069C0D8[];

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 pad[0x20 - 0xC];
    s32 unk20;
    s32 unk24;
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Driver_setPitch(s32, s32);
extern s32 sdpr2_getPairLag(void);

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

s32 sdpr2Pair_setPitch(s32 id, s32 vol)
{
    SdPr2Slot *p;
    s32 r1, r2;
    s32 v;

    if (OutOfRange(id, 0, 63) == -1)
        return OutOfRange(id, 0, 63);
    p = sdpr2_getSlot(id);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1 && p->unk8 == -1)
        return -1;
    r1 = sdpr2Driver_setPitch(p->unk4, vol);
    v = vol;
    if (p->unk28 > 0) {
        v = vol * D_0069C0D8[sdpr2_getPairLag()];
        v /= 4096;
    }
    r2 = sdpr2Driver_setPitch(p->unk8, v);
    if (r1 == -1 && r2 == -1)
        return -1;
    p->unk20 = vol;
    return 0;
}
