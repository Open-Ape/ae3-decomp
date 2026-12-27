#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 D_0072C650[2];

void Sg2Slot_keyOffAll(void) {
    s32 intr = DIntr();
    D_0072C650[0] |= 0xFFFFFF;
    D_0072C650[1] |= 0xFFFFFF;
    if (intr)
        EIntr();
}
