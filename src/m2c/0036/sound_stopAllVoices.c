#include "common.h"
#include "m2c_macros.h"

M2C_UNK sdpr2_stopModule(M2C_UNK, M2C_UNK);
M2C_UNK Sg2Sep_stopAll();

/* Silences all running sound effects in both sound libraries at once, for example when an area is left, its scene
 * restarts or the game ends. */
void sound_stopAllVoices(void) {
    sdpr2_stopModule(1, 1);
    Sg2Sep_stopAll();
}
