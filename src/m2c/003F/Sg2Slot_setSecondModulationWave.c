#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 Sg2SlotHandle_isValid(s32);
void *Sg2SlotHandle_getSlot();

/* Chooses the wave table for the second modulation of a voice; nothing calls this. */
void Sg2Slot_setSecondModulationWave(s32 arg0, s32 arg1) {
    void *temp_s2;

    temp_s2 = Sg2SlotHandle_getSlot(arg0);
    if ((Sg2SlotHandle_isValid(arg0) != 0) && (arg1 != 0)) {
        M2C_FIELD(temp_s2, s32 *, 0xA4) = arg1;
        M2C_FIELD(temp_s2, s32 *, 0xA8) = arg1;
        M2C_FIELD(temp_s2, s32 *, 0xAC) = (s32) (arg1 + 0x3C);
    }
}
