/* matching device: -Os -G0 -fno-delayed-branch. Retail has `addu t4,a0,s0` in the delay slot of the branch and the
   handle load in the delay slot of the call. When the compiler fills the branch slot with that sum itself, the
   assembler leaves a nop after the jal (observed: 196 bytes). With the sum as the last instruction in front of
   the branch and both slots left to the assembler the code is retail's. */
#include "common.h"

/* Layout inferred from 32-byte slots and the parameter stores. */
void func_0038EBB8(void **, f32, f32);

void func_0038B260(u32 base, s32 index, f32 x, f32 y)
{
    u32 start = base + 4;
    u32 off = (u32)index << 5;
    s32 *state = (s32 *)(off + start);
    s32 mode = *state;
    s32 live = (mode != 1) & (mode != 5) & (mode != 0);
    /* matching device: retail keeps the handle address in t4. */
    register u32 slot asm("t4");

    /* matching device: the slot address is formed after the test value, directly in front of the branch. */
    asm("" : "+r"(off) : "r"(live));
    slot = base + off;
    if (live) {
        func_0038EBB8(*(void ***)(slot + 8), x, y);
        /* matching device: retail forms the slot address again after the call. */
        asm("" : "+r"(off));
        *(f32 *)(off + base + 16) = x + 0.1f;
        *(f32 *)((u8 *)state + 16) = (y + 0.7f) - 0.3f;
    }
}
