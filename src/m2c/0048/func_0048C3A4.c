#include "common.h"

typedef struct {
    u128 b;
    u128 c;
    f32 f;
    u128 a;
    s64 d;
} Record;

void func_0048C3A4(Record *self, u128 a, u128 b, u128 c, f32 f, s64 d)
{
    self->d = d;
    self->b = b;
    self->f = f;
    self->a = a;
    self->c = c;

}


