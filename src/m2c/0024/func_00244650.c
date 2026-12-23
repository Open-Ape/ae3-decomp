#include "common.h"

typedef struct {
    void *impl;
} S_244650;

u8 func_00244CA8(void *self, u128 start, u128 end, f32 radius, u8 include, u8 exclude, void *ignore, void *out);

s32 func_00244650(S_244650 *self, u128 start, u128 end, u8 include, u8 exclude, void *ignore, void *out, f32 radius)
{
    return func_00244CA8(self->impl, start, end, radius, include, exclude, ignore, out);
}
