#include "common.h"

typedef struct {
    void *impl;
} S_244608;

u8 func_00244938(void *self, u128 start, f32 radius, u8 include, u8 exclude, void *ignore, void *out);

s32 func_00244608(S_244608 *self, u128 start, u8 include, u8 exclude, void *ignore, void *out, f32 radius)
{
    return func_00244938(self->impl, start, radius, include, exclude, ignore, out);
}
