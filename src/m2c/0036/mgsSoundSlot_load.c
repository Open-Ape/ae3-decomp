#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundResourceSlot_load(void *, M2C_UNK, M2C_UNK);
extern void *D_00698028;

/* Loads the sound effects of the minigame Mesal Gear Solid; called by mgsSounds_load. */
void mgsSoundSlot_load(void) {
    SoundResourceSlot_load(D_00698028, 0, 0);
}
