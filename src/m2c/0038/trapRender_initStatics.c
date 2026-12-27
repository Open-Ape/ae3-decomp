#include "common.h"

extern u8 D_00745E90[];
void TrapRender_construct(void *);
void TrapRender_destruct(void *);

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

/* Makes the static process that draws the ropes at the start of the program and takes it down at the end. */
void trapRender_initStatics(s32 init, s32 priority)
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
        TrapRender_construct(D_00745E90);
    if (!(mismatch | init))
        TrapRender_destruct(D_00745E90);
}
