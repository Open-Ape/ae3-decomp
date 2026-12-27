#include "common.h"

typedef struct {
    u8 pad[0x24];
    s32 (*fn24)(s32);
} SdCallbacks;

extern SdCallbacks *D_00746DF8;

static inline s32 CheckFunc(void *f)
{
    return f != NULL ? 0 : -1;
}

s32 sdpr2Driver_getStatus(s32 arg)
{
    s32 ret = -1;
    s32 (*f)(s32);

    if (D_00746DF8 == NULL)
        return ret;
    f = D_00746DF8->fn24;
    if (CheckFunc(f) == -1)
        return ret;
    return f(arg);
}
