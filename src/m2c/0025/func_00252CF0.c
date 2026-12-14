#include "common.h"

typedef struct {
    void *impl;
} S_252CF0;

u8 func_00252170(void *self, u8 arg1);

s32 func_00252CF0(S_252CF0 *self, u8 arg1)
{
    return func_00252170(self->impl, arg1);
}
