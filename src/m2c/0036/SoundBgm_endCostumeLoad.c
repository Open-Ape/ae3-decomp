#include "common.h"

extern s8 D_00697F1C;

/* Ends the loading of costume music; pieces loaded from now on get their own memory again. */
void SoundBgm_endCostumeLoad(void) {
    D_00697F1C = 0;
    return;
}
