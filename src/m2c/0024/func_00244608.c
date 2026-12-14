#include "common.h"

typedef struct {
    void *impl;
} S_244608;

u8 func_00244938(void *self, s32 arg1, u8 arg2, u8 arg3);

s32 func_00244608(S_244608 *self, s32 arg1, u8 arg2, u8 arg3)
{
    return func_00244938(self->impl, arg1, arg2, arg3);
}
