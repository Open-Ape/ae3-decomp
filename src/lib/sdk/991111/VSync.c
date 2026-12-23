#include "common.h"

/* libkernel glue VSync: clear INTC_STAT VBLANK_START (bit 2), wait for the next one, clear it again.
 * Matches with ee-gcc 2.9-ee-991111 -O2 -G0 (not 2.96: 2.96 annuls the first branch, beqzl, and
 * schedules the second store's ori before li). The sync.l is Sony's own statement after the INTC write. */
#define INTC_STAT ((volatile u32 *)0x1000F000)

s32 DIntr(void);
s32 EIntr(void);

void VSync(void)
{
    s32 oldei;

    oldei = DIntr();
    *INTC_STAT = 4;
    __asm__ volatile("sync.l");
    if (oldei) {
        EIntr();
    }
    while (!(*INTC_STAT & 4)) {
    }
    oldei = DIntr();
    *INTC_STAT = 4;
    __asm__ volatile("sync.l");
    if (oldei) {
        EIntr();
    }
}
