/* matching device: -fno-schedule-insns preserves the instruction order. */
/* Resize a pair table to n entries and fill it from two parallel arrays. */
#include "common.h"

struct Pair {
    s32 a;
    s32 b;
};

struct PairTable {
    Pair *p;
    s32 n;
};

extern "C" void func_00240E7C(PairTable *self, const s32 *xs, const s32 *ys, s32 n);

void func_00240E7C(PairTable *self, const s32 *xs, const s32 *ys, s32 n)
{
    if (self->n != n) {
        delete[] self->p;
        self->n = n;
        self->p = new Pair[n];
    }
    for (s32 i = 0; i < self->n; i++) {
        s32 y = ys[i];
        s32 x = xs[i];
        Pair *dst = &self->p[i];
        dst->a = x;
        dst->b = y;
    }
}
