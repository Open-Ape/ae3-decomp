#include "common.h"

struct C3 { char r, g, b; };
struct T {
    int f0;
    C3 c;
    u8 pad7[9];
    u128 q10;
    f32 f20;
    u8 pad24[0xC];
    u128 q30;
    f32 f40;
};

extern "C" T *func_005079D0(T *d, const T *s)
{
    d->c = s->c;
    d->q10 = s->q10;
    d->f20 = s->f20;
    d->q30 = s->q30;
    d->f40 = s->f40;
    return d;
}
