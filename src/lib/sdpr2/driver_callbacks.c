#include "common.h"

typedef struct {
    u8 padding[0x28];
    s32 (*callback28)(s32);
    s32 (*callback2c)(s32, s32);
    s32 (*callback30)(s32, s32, s32);
} SdPr2Callbacks;

extern SdPr2Callbacks *D_00746DF8;
extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00722058[];

static inline s32 CheckPtr(void *p)
{
    if (p == NULL) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00722058);
        return -1;
    }
    return 0;
}

s32 sdpr2Driver_callOneArgument(s32 a)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->callback28) == -1)
        return CheckPtr(D_00746DF8->callback28);
    return D_00746DF8->callback28(a);
}

s32 sdpr2Driver_callTwoArguments(s32 a, s32 b)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->callback2c) == -1)
        return CheckPtr(D_00746DF8->callback2c);
    return D_00746DF8->callback2c(a, b);
}

s32 sdpr2Driver_callThreeArguments(s32 a, s32 b, s32 c)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->callback30) == -1)
        return CheckPtr(D_00746DF8->callback30);
    return D_00746DF8->callback30(a, b, c);
}
