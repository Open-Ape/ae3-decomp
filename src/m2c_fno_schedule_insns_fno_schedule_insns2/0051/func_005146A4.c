#include "common.h"

typedef struct {
    u128 q00;
    u128 q10;
    s32 i20;
    s32 i24;
    s32 i28;
    s32 i2C;
    u8 flag30;
} Record;

void func_005146A4(Record *d, const Record *s)
{
    /* matching device: disable both scheduling passes to preserve the interleaved copy order. */
    u128 q00 = s->q00;
    u8 flag30 = s->flag30;
    d->q00 = q00;
    s32 i20 = s->i20;
    u128 q10 = s->q10;
    s32 i24 = s->i24;
    s32 i28 = s->i28;
    s32 i2C = s->i2C;
    d->flag30 = flag30;
    d->q10 = q10;
    d->i20 = i20;
    d->i24 = i24;
    d->i28 = i28;
    d->i2C = i2C;
}
