#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00722058[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 (*unk1C)(s32, s32);
} SdPr2Callbacks;

extern SdPr2Callbacks *D_00746DF8;

static inline s32 CheckPtr(void *p)
{
    if (p == NULL) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00722058);
        return -1;
    }
    return 0;
}

s32 sdpr2Driver_setReverb(s32 a, s32 b)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->unk1C) == -1)
        return CheckPtr(D_00746DF8->unk1C);
    D_00746DF8->unk1C(a, b);
    return 0;
}
