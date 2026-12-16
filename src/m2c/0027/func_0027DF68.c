#include "common.h"

typedef struct {
    u64 a, b;
} Pair;

typedef struct {
    u8 pad[8];
    Pair p[17];
} Obj;

typedef struct {
    u32 mt[624];
    s32 mti;
} MTState;

extern MTState D_00698E48;
s64 func_0036F444(MTState *rng);

void func_0027DF68(Obj *self)
{
    s32 i = 0;

    do {
        Pair *entry = (Pair *)((i * 16) + (s32)self->p);
        u64 mask = 0xF0007;
        u64 keep = 0x3E001E;
        u64 value = func_0036F444(&D_00698E48);

        value &= mask;
        entry->a = ((entry->a + value) & keep) >> 1;
        ++i;
        __asm__("" : "+r"(mask)); /* matching device: retain the mask across the second call. */
        value = func_0036F444(&D_00698E48);
        value &= mask;
        entry->b = ((entry->b + value) & keep) >> 1;
    } while (i < 17);
}
