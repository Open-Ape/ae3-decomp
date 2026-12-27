#include "common.h"

void mgsSoundSlot_unload();
extern u8 D_00697F95;

/* Removes the sound effects of Mesal Gear Solid if they are loaded, when the minigame is left or costume music needs
 * the memory. */
void mgsSounds_unload(void) {
#ifdef VERSION_SCPS_15096
    costumeBgm_forgetName();
    mgsSoundSlot_unload();
#else
    if (D_00697F95 != 0) {
        costumeBgm_forgetName();
        mgsSoundSlot_unload();
        D_00697F95 = 0;
    }
#endif
}
