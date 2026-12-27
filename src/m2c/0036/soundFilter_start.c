#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsVoices_addPrefixes();
M2C_UNK soundFilter_addWaterStarts();
M2C_UNK soundFilter_clearLists();
extern s8 D_006980F0;
extern s8 D_006980FC;

/* Prepares the rules that decide which sounds are played, when the sound system starts. */
void soundFilter_start(void) {
#ifndef VERSION_SCPS_15096
    D_006980F0 = 1;
#endif
    D_006980FC = 0;
    soundFilter_clearLists();
    mgsVoices_addPrefixes();
    soundFilter_addWaterStarts();
}
