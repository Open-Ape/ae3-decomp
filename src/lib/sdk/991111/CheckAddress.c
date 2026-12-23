#include "common.h"

/* libdma helper: converts a scratchpad address (0x7xxxxxxx) to its DMA form, with the SPR bit (bit 31) set.
 * Built with EE GCC 2.9-991111 at -O2 -G0 (folder build.compiler): 2.96 fills the bne delay slot with
 * lui 0x8000 because it treats the return register v0 as live at the branch target; 991111 does not.
 * The neighbour sceDmaGetChan (channel table lookup) also matches only with 991111. */
u32 CheckAddress(u32 addr) {
    if ((addr >> 28) == 7) {
        addr &= 0x0FFFFFFF;
        addr |= 0x80000000;
    }
    return addr;
}
