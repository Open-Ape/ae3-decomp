#include "common.h"

s32 *Sg2SlotHandle_getSlot(s32);
s32 Sg2SlotHandle_isValid(s32);

/* Sets how fast the vibrato of a voice runs, 0 to 127; vibrato is active only when speed and depth are both set. */
void Sg2Slot_setVibratoSpeed(s32 arg0, s32 arg1) {
    s32 *p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        if (arg1 != 0) {
            arg1 = 240 / (60 - (arg1 * 58) / 127);
        }
        p[0x80 / 4] = arg1;
        p[0x88 / 4] = 0;
        if (arg1 != 0 && p[0x84 / 4] != 0) {
            p[0] |= 0x400;
        } else {
            p[0] &= ~0x400;
        }
    }
}
