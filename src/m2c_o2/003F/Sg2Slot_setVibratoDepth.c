#include "common.h"

s32 *Sg2SlotHandle_getSlot();
s32 Sg2SlotHandle_isValid(s32);

/* Sets how strong the vibrato of a voice is, 0 to 127; the value is doubled for voices of music sequences. */
void Sg2Slot_setVibratoDepth(s32 arg0, s32 arg1) {
    s32 *p;
    s32 v;

    p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        if (arg1 != 0) {
            v = arg1;
            if (p[1] == 1) {
                v = arg1 << 1;
            }
        } else {
            v = 0;
        }
        p[0x84 / 4] = v;
        if (arg1 != 0 && p[0x80 / 4] != 0) {
            p[0] |= 0x400;
        } else {
            p[0] &= ~0x400;
        }
    }
}
