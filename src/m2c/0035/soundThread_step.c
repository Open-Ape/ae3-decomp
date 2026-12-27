#include "common.h"
#include "m2c_macros.h"

M2C_UNK sdpr2_update();
M2C_UNK Sg2Callbacks_run();
s32 Sg2Iop_isBusy();
extern s32 D_00697D68;

/* One round of the sound thread, once per picture: advances the sound libraries unless the sound processor is still
 * busy with the last request. */
void soundThread_step(void) {
    D_00697D68 += 1;
    if (Sg2Iop_isBusy() == 0) {
        Sg2Callbacks_run();
        sdpr2_update();
    }
}
