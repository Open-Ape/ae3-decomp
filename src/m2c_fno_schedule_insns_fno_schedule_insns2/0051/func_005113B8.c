#include "common.h"

typedef struct {
    u128 a;
    u128 b;
    u128 c;
    f32 f;
    u8 g;
} Record;

void func_005113B8(Record *d, const Record *s)
{
    /* matching device: disable both scheduling passes to preserve the interleaved copy order. */
    u128 a = s->a;
    u8 g = s->g;
    d->a = a;
    f32 f = s->f;
    u128 b = s->b;
    u128 c = s->c;
    d->g = g;
    d->b = b;
    d->c = c;
    d->f = f;
}
