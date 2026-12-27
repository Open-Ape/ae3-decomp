#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721EA0[];
extern char D_00721EC8[];

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 padC[0x18 - 0xC];
    s32 unk18;
    s32 unk1C;
} SdPr2Slot;

extern SdPr2Slot *sdpr2_getSlot(s32);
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

s32 sdpr2Single_setVolume(s32 no, s32 b)
{
    SdPr2Slot *p;

    if (ErrOutOfRange(no, 0, 63) == -1)
        return ErrOutOfRange(no, 0, 63);
    p = sdpr2_getSlot(no);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1)
        return -1;
    if (sdpr2Single_applyPan(p->unk4, b, p->unk18) == -1)
        return sdpr2Single_applyPan(p->unk4, b, p->unk18);
    p->unk1C = b;
    return 0;
}
