/* matching device: -Os -G0 -fno-cprop-registers for instruction scheduling and register allocation. */
#include "common.h"

extern s32 D_006A3318, D_006A331C;
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);

void func_002224E0(s32 *p)
{
    /* matching device: keep the destination in t6 during the first constant load. */
    register s32 *dest asm("t6") = p;

    *dest = 0;
    /* matching device: keep the unit scale in f20 across the first call. */
    register f32 a asm("$f20") = 1.0f;
    /* matching device: keep the second scale in f21 across the first call. */
    register f32 b asm("$f21") = 0.08f;
    func_002ABCA0(D_006A3318, a, b);
    func_002B8354(D_006A331C, a, b);
}
