#include "common.h"

typedef struct Sg2Voice { u8 pad[0xE8]; } Sg2Voice;
Sg2Voice *Sg2SlotHandle_getSlot(s32);
s32 Sg2SlotHandle_isValid(s32);

/* Returns the present pan position of a voice, from which a ramp computes its step. */
s32 Sg2Slot_getTonePan(s32 voice)
{
    Sg2Voice *v = Sg2SlotHandle_getSlot(voice);
    return Sg2SlotHandle_isValid(voice) ? *(s32 *)(v->pad + 0x5C) : 0;
}
