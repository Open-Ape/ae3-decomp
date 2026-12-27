#include "common.h"

void mgsSoundSlot_load();
extern u8 D_00697F95;

/* Loads the sound effects of the minigame Mesal Gear Solid when its title screen begins; they take the memory of the
 * costume music. */
void mgsSounds_load(void) {
    mgsSoundSlot_load();
#ifndef VERSION_SCPS_15096
    D_00697F95 = 1;
#endif
}
