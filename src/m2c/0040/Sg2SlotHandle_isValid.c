#include "common.h"

s32 Sg2SlotHandle_toIndex(s32);
s32 Sg2Slot_isGoodIndex(u32);

/* Tells whether a voice handle is still valid. */
s32 Sg2SlotHandle_isValid(s32 voice)
{
    return Sg2Slot_isGoodIndex(Sg2SlotHandle_toIndex(voice));
}
