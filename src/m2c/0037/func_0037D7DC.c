#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 func_005E9A20(void *, Name *);

typedef struct {
    s32 f0;
    u8 *inner;
} Object;

s32 func_0037D7DC(Object *self, Name *name)
{
    Name copy = *name;
    Name arg = copy;
    return func_005E9A20(self->inner + 4, &arg) != 0;
}

