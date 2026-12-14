#include "common.h"

typedef struct {
    void *impl;
} S_252DFC;

u8 func_00250318(void *arg0, s32 arg1);

s32 func_00252DFC(S_252DFC *self, u8 arg1)
{
    return func_00250318(self->impl, arg1);
}
