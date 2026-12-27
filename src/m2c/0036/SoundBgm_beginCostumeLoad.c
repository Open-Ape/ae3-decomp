#include "common.h"

extern s8 D_00697F1C;

/* Tells the music loader that the next piece belongs to a costume and has to use the memory reserved for it. */
void SoundBgm_beginCostumeLoad(void) {
    D_00697F1C = 1;
}
