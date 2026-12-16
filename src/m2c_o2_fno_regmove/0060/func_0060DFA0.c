/* matching device: -fno-regmove preserves the instruction order. */
#include "common.h"

typedef struct {
    u8 pad0[0x260];
    s32 *begin;
    s32 *end;
    u8 pad268[0x10];
    f32 interval;
} Track;

u32 func_0060DFA0(Track *t, f32 time)
{
    u32 i = time / t->interval;
    u32 last = (t->end - t->begin) - 1;
    if (i > last)
        return last;
    return i;
}
