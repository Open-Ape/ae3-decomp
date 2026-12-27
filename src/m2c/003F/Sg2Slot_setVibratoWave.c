#include "common.h"
#include "m2c_macros.h"

s32 Sg2SlotHandle_isValid();
s32 *Sg2SlotHandle_getSlot();

/* Chooses the wave table, 60 bytes long, that shapes the vibrato of a voice; a null pointer keeps the default. */
void Sg2Slot_setVibratoWave(s32 arg0, s32 arg1) {
    s32 *temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        if (var_s0 != 0) {
            temp_v0 = Sg2SlotHandle_getSlot(var_s1);
            M2C_FIELD(temp_v0, s32 *, 0x90) = var_s0;
            M2C_FIELD(temp_v0, s32 *, 0x94) = (s32) (var_s0 + 0x3C);
            M2C_FIELD(temp_v0, s32 *, 0x8C) = var_s0;
        }
    }
}
