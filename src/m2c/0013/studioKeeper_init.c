#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK bzero(s32, s32);

/* Clears the sound track, one byte for each frame, when the film mode starts. */
void studioKeeper_init(void *arg0) {
    bzero(M2C_FIELD(arg0, s32 *, 0xC), D_006A59F8->frames);
}
