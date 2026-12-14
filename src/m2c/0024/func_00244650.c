#include "common.h"

typedef struct {
    void *impl;
} S_244650;

u8 func_00244CA8(void *self, s32 arg1, s32 arg2, u8 arg3, u8 arg4);

s32 func_00244650(S_244650 *self, s32 arg1, s32 arg2, u8 arg3, u8 arg4)
{
    return func_00244CA8(self->impl, arg1, arg2, arg3, arg4);
}
