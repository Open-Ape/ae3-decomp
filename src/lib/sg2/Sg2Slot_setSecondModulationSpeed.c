#include "common.h"

typedef struct Sg2Voice {
    u32 flags;
    u8 pad[0x94];
    u32 a, b;
    u8 tail[0x48];
} Sg2Voice;

Sg2Voice *Sg2SlotHandle_getSlot(s32);
s32 Sg2SlotHandle_isValid(s32);

void Sg2Slot_setSecondModulationSpeed(s32 voice, s32 value)
{
    Sg2Voice *v = Sg2SlotHandle_getSlot(voice);
    if (Sg2SlotHandle_isValid(voice)) {
        f32 x;
        if (value) {
            x = (f32)value;
            x *= (20.0f / 127.0f);
        } else {
            x = 0.0f;
        }
        v->a = (u32)x;
        if (x != 0.0f && (f32)v->b != 0.0f)
            v->flags |= 0x800;
        else
            v->flags &= ~0x800;
    }
}
