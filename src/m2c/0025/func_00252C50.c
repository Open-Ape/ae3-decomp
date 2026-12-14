#include "common.h"

typedef struct {
    void *impl;
} S_252C50;

u8 func_002520F8(void *self, u8 wait);

s32 func_00252C50(S_252C50 *self, u8 wait)
{
    return func_002520F8(self->impl, wait);
}
