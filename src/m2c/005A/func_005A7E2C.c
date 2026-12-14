#include "common.h"

typedef struct {
    s32 f0, f4, f8;
    u128 q10, q20, q30;
    s32 f40, f44, f48, f4C, f50, f54;
} Object;

void func_005A7E2C(Object *self)
{
    u128 zero = 0;
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    self->q10 = zero;
    self->q20 = zero;
    self->q30 = zero;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f4C = 0;
    self->f50 = 0;
    self->f54 = 0;
}
