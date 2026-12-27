#include "common.h"
#include "m2c_macros.h"

M2C_UNK sg2_setMasterVolume(M2C_UNK, M2C_UNK, M2C_UNK);

/* Sets both cores of the sound chip to full volume; last step of the start of the Sg2 library. */
void sg2_setMasterVolumeMax(void) {
    sg2_setMasterVolume(0, 0x3FFF, 0x3FFF);
    sg2_setMasterVolume(1, 0x3FFF, 0x3FFF);
}
