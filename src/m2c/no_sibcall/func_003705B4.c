/* matching device: -fno-optimize-sibling-calls preserves the retail instruction order. */
#include "common.h"

void func_0036D07C(void *);
void func_0036D134(void *);

typedef struct {
    s32 ready;
    u8 lock[1];
} Guard;

extern Guard D_00745040;

void func_003705B4(s32 phase, s32 id)
{
    s32 other = id ^ 0xFFFF;
    if ((other | (phase ^ 1)) == 0) {
        /* matching device: subtract a negative displacement to keep the guard base live. */
        func_0036D07C((void *)((u32)&D_00745040 - (-4)));
        D_00745040.ready = 1;
    }
    if ((other | phase) == 0) {
        u8 *slot = (u8 *)&D_00745040;
        func_0036D134(slot + 4);
    }
}
