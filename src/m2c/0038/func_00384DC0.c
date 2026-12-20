#include "common.h"

extern u8 D_00745E90[];
void func_00384B7C(void *);
void func_00384C04(void *);

/* matching device: return the guard to keep each test separate. */
static inline s32 Wait(s32 skip)
{
    s32 n = 63;
    do {
        --n;
        /* matching device: five idle instructions in each iteration. The counter is an in/out operand so that the
           block is an ordinary instruction for the scheduler and the end value is loaded before it. */
        asm("nop\n\tnop\n\tnop\n\tnop\n\tnop" : "+r"(n));
    } while (n != -1);
    return skip;
}

void func_00384DC0(s32 init, s32 priority)
{
    s32 mismatch = priority ^ 0xFFFF;
    s32 skip = init ^ 1;
    if (!(mismatch | skip))
        skip = Wait(skip);
    if (!(mismatch | skip))
        skip = Wait(skip);
    if (!(mismatch | skip))
        skip = Wait(skip);
    if (!(mismatch | skip))
        func_00384B7C(D_00745E90);
    if (!(mismatch | init))
        func_00384C04(D_00745E90);
}
