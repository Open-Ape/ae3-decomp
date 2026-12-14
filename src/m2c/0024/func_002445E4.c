#include "common.h"

typedef struct {
    void *impl;
} S_2445E4;

u8 func_002447A0(void *self, s32 arg1, u8 arg2, u8 arg3);

s32 func_002445E4(S_2445E4 *self, s32 arg1, u8 arg2, u8 arg3)
{
    return func_002447A0(self->impl, arg1, arg2, arg3);
}
