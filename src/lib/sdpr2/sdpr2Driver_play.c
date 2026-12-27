#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00722058[];

typedef struct {
    s32 (*unk0)(s32, s32, s32, s32, s32, s32, s32);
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

s32 sdpr2Driver_play(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->unk0) == -1)
        return CheckPtr(D_00746DF8->unk0);
    return D_00746DF8->unk0(a0, a1, a2, a3, a4, a5, a6);
}
