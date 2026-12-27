#include "common.h"

/* Sg2 sound engine: set a channel's pair of 16-bit parameters (+0x6C/+0x6E) and forward them as command 2. */
s32 Sg2Iop_queueCommand(s32, u32, u16, u16);
s32 Sg2SlotHandle_isValid(s32);
u32 Sg2SlotHandle_toIndex(s32);
u8 *Sg2SlotHandle_getSlot(s32);

/* Sets the volume envelope of a voice in the format of the sound chip; 0 and 8 make it end almost at once. */
void Sg2Slot_setEnvelope(s32 arg0, u16 arg1, u16 arg2) {
    u8 *p;

    p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        *(u16 *)(p + 0x6C) = arg1;
        *(u16 *)(p + 0x6E) = arg2;
        Sg2Iop_queueCommand(2, Sg2SlotHandle_toIndex(arg0), arg1, arg2);
    }
}
