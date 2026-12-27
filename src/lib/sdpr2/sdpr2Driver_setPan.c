#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00722058[];

typedef struct {
    u8 pad0[0x18];
    s32 (*unk18)(s32, s32, s32, s32, s32);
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

s32 sdpr2Driver_setPan(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->unk18) == -1)
        return CheckPtr(D_00746DF8->unk18);
    D_00746DF8->unk18(a, b, c, d, e);
    return 0;
}
