#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsVoices_disable();
M2C_UNK soundFilter_clearLists();

/* Clears the rules that decide which sounds are played, when the sound system ends. */
void soundFilter_finish(void) {
    soundFilter_clearLists();
    mgsVoices_disable();
}
