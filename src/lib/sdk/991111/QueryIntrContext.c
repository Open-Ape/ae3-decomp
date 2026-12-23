#include "common.h"

/* Reads the COP0 Status register and returns 1 when the IE bit (bit 0) is
 * clear. Retail uses the mfc0 result in the very next instruction with no
 * hazard nop (the original is hand-written assembly), so the single mfc0 is
 * emitted under .set noreorder to keep the assembler from inserting one. */
s32 QueryIntrContext(void)
{
    u32 status;

    __asm__ volatile(".set noreorder\n\tmfc0 %0, $12\n\t.set reorder" : "=r"(status));
    return (status ^ 1) & 1;
}
