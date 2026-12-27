#include "common.h"

s32 *Sg2SlotHandle_getSlot();
s32 Sg2SlotHandle_isValid(s32);

/* Chooses whether the left or right output of a voice is phase inverted. */
void Sg2Slot_setVolumePhase(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;

    p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        *(s16 *)((u8 *)p + 0x7C) = arg1;
        *(s16 *)((u8 *)p + 0x7E) = arg2;
        p[0] |= 0x100;
    }
}
