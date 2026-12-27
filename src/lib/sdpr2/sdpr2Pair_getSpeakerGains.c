#include "common.h"

typedef struct { s32 a, b, c, d, e; } Sdpr2Info;

typedef struct {
    void *func;
    s32 unk4;
    s32 unk8;
    u8 pad[0x10 - 0xC];
    s32 unk10;
    u8 pad2[0x1C - 0x14];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
} SdPr2Slot;

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern SdPr2Slot *sdpr2_getSlot(s32);
extern s32 sdpr2_computeSpeakerGains(s32, s32, s32, s32, Sdpr2Info *);
extern char D_00721D38[];
extern char D_00721D60[];

static inline s32 ErrOutOfRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721D38, v);
        return -1;
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721D60, v);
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

s32 sdpr2Pair_getSpeakerGains(s32 no, Sdpr2Info *out)
{
    SdPr2Slot *p;

    if (ErrOutOfRange(no, 0, 63) == -1)
        return ErrOutOfRange(no, 0, 63);
    p = sdpr2_getSlot(no);
    if (p == NULL)
        return -1;
    if (p->unk4 == -1 && p->unk8 == -1)
        return -1;
    ClearInfo(out);
    sdpr2_computeSpeakerGains(p->unk1C, p->unk10, p->unk24, 0, out);
    sdpr2_computeSpeakerGains(p->unk1C, p->unk10, p->unk24, 1, out);
    return 0;
}
