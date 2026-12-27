#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721D38[];
extern char D_00721D60[];

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 padC[0x28 - 0xC];
    s32 unk28;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2Driver_stop(s32, s32);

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

s32 sdpr2Pair_stop(s32 id, s32 b)
{
    SdPr2Slot *p;
    s32 r1, r2;

    if (OutOfRange(id, 0, 63) == -1)
        return OutOfRange(id, 0, 63);
    p = sdpr2_getSlot(id);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1 && p->unk8 == -1)
        return -1;
    r1 = sdpr2Driver_stop(p->unk4, b);
    r2 = sdpr2Driver_stop(p->unk8, b);
    if (r1 == -1 && r2 == -1)
        return -1;
    p->unk4 = -1;
    p->unk8 = -1;
    p->unk28 = 0;
    return 0;
}
