#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00722058[]; /* "SDPR2 ERR Ca..." */

typedef struct {
    u8 pad[0x20];
    s32 (*callback)(s32, s32);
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

s32 sdpr2Driver_setCore(s32 a, s32 b)
{
    if (CheckPtr(D_00746DF8) == -1)
        return CheckPtr(D_00746DF8);
    if (CheckPtr(D_00746DF8->callback) == -1)
        return CheckPtr(D_00746DF8->callback);
    D_00746DF8->callback(a, b);
    return 0;
}
