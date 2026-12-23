/* Reads a 40-byte snapshot from func_00103004 with interrupts disabled and returns it by value. */
#include "common.h"

typedef struct {
    s32 w[10];
} Snapshot;

s32 func_0043FBA0(void); /* DIntr-style: disables interrupts, returns the previous state */
s32 EIntr(void); /* re-enables interrupts */
Snapshot func_00103004(void);

Snapshot func_001019B8(void)
{
    Snapshot s;
    Snapshot unused; /* never used, but its stack slot is in retail's frame (0x80 instead of 0x50) */
    s32 st = func_0043FBA0();
    s = func_00103004();
    if (st)
        EIntr();
    return s;
}
