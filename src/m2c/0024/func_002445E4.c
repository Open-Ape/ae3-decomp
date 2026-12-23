#include "common.h"

typedef struct {
    void *impl;
} S_2445E4;

u8 func_002447A0(void *, u128, u8, u8, void *, void *);

s32 func_002445E4(S_2445E4 *self, u128 arg1, u8 arg2, u8 arg3, void *arg4, void *arg5)
{
    return func_002447A0(self->impl, arg1, arg2, arg3, arg4, arg5);
}
