#include "common.h"

typedef struct {
    u8 pad[0x3C];
    void *items[1];
} S_252358;

u8 func_0024F1D8(void *item, s32 arg1);

u8 func_00252358(S_252358 *self, s32 index, s32 arg2)
{
    void **p = (void **)self + index;

    return func_0024F1D8(p[15], arg2);
}
