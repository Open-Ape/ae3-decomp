// Sg2: read field 0x10 of entry idx of the 0x14-byte table D_0074B280 with interrupts disabled (DIntr / EIntr)
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Sg2Entry;

extern Sg2Entry D_0074B280[];
s32 DIntr();
s32 EIntr();

s32 Sg2Iop_getSlowCommandState(s32 idx) {
    s32 r;
    s32 intr = DIntr();
    r = D_0074B280[idx].f10;
    if (intr) {
        EIntr();
    }
    return r;
}
