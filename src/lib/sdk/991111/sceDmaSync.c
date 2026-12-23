#include "common.h"

void WaitDma(volatile u32 *chcr);

/* sceDmaSync by its behaviour: mode 1 only tells whether the channel is busy (bit 8 of CHCR), else it waits. */
s32 sceDmaSync(volatile u32 *chcr, s32 mode, s32 timeout)
{
    if (mode == 1)
        return (*chcr >> 8) & 1;
    WaitDma(chcr);
    return 0;
}
