#include "common.h"

s32 DIntr();
s32 Sg2Slot_takeNextFree(s32, s32);
s32 EIntr();

/* Takes a free voice and returns its handle or -1; the wish for a certain SPU core has no effect. */
s32 Sg2Slot_allocate(s32 type) {
    s32 start = 0;
    s32 end = 0x30;
    s32 intr;
    s32 ret;
    s32 n;

    switch (type) {
    case 0:
        end = 0x18;
        n = 0x30 / (end - start);
        break;
    case 1:
        start = 0x18;
        n = 0x30 / (end - start);
        break;
    case 2:
        n = 0x30 / (end - start);
        break;
    }
    intr = DIntr();
    ret = Sg2Slot_takeNextFree(start, end);
    if (intr != 0) {
        EIntr();
    }
    return ret;
}
