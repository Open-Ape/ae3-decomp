#include "common.h"

typedef struct {
    void *impl;
} S_24462C;

u8 func_00244AD4(void *, u128, u128, u8, u8, void *, void *);

s32 func_0024462C(S_24462C *self, u128 arg1, u128 arg2, u8 arg3, u8 arg4, void *arg5, void *arg6)
{
    return func_00244AD4(self->impl, arg1, arg2, arg3, arg4, arg5, arg6);
}
