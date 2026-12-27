#include "common.h"

extern s32 D_00697F8C;

/* Forgets whose voice is loaded, so that the next choice of boy or girl loads the sounds again. */
void playerVoice_reset(void) {
    D_00697F8C = 0;
}
