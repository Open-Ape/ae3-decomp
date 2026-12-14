#include "common.h"

typedef struct {
    void *impl;
} S_252D74;

u8 func_00252640(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_00252D74(S_252D74 *self, s32 arg1, s32 arg2, s32 arg3, u8 arg4)
{
    return func_00252640((s32)self->impl, arg1, arg2, arg3, arg4);
}
