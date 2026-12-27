#include "common.h"

s32 sh_isValid(s32);
s32 *sh_getPointer(s32);
s32 Sg2Slot_listOfOwner(s32 *, s32);
s32 Sg2SlotHandle_toIndex(s32);
void Sg2Slot_addKeyOff(u32, s32);

/* Lets all notes of a player go, so that they fade with their own release. */
void Sg2Mod_releaseVoices(s32 arg0) {
    s32 buf[0x30];
    s32 i;

    if (sh_isValid(arg0) != 0) {
        for (i = Sg2Slot_listOfOwner(buf, sh_getPointer(arg0)[1]) - 1; i >= 0; i--) {
            Sg2Slot_addKeyOff(Sg2SlotHandle_toIndex(buf[i]) >= 24,
                          Sg2SlotHandle_toIndex(buf[i]) < 24 ? 1 << Sg2SlotHandle_toIndex(buf[i])
                                                     : 1 << (Sg2SlotHandle_toIndex(buf[i]) - 24));
        }
    }
}
