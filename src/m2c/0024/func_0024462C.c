#include "common.h"

typedef struct {
    void *impl;
} S_24462C;

u8 func_00244AD4(void *self, s32 arg1, s32 arg2, u8 arg3, u8 arg4);

s32 func_0024462C(S_24462C *self, s32 arg1, s32 arg2, u8 arg3, u8 arg4)
{
    return func_00244AD4(self->impl, arg1, arg2, arg3, arg4);
}
