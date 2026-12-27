#include "common.h"

s32 sh_isValid(s32);
void *sh_getPointer(s32);
s32 Sg2Slot_listOfOwner(s32 *, s32);
s32 Sg2Slot_setEnvelope(s32, s32, s32);
s32 Sg2SlotHandle_toIndex(s32);
s32 Sg2Slot_addKeyOff(s32, s32);

/* Ends all notes of a player almost at once. */
void Sg2Mod_cutVoices(s32 arg0) {
    s32 buf[48];
    s32 i;
    s32 hi;
    s32 mask;

    if (sh_isValid(arg0) != 0) {
        for (i = Sg2Slot_listOfOwner(buf, *(s32 *)((u8 *)sh_getPointer(arg0) + 4)) - 1; i >= 0; i--) {
            Sg2Slot_setEnvelope(buf[i], 0, 8);
            hi = Sg2SlotHandle_toIndex(buf[i]) >= 0x18;
            if (Sg2SlotHandle_toIndex(buf[i]) < 0x18) {
                mask = 1 << Sg2SlotHandle_toIndex(buf[i]);
            } else {
                mask = 1 << (Sg2SlotHandle_toIndex(buf[i]) - 0x18);
            }
            Sg2Slot_addKeyOff(hi, mask);
        }
    }
}
