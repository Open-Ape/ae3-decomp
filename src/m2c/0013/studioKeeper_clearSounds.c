#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK bzero(s32, s32);

/* Removes all sound effects from the film; called when the player begins a new sound track. */
void studioKeeper_clearSounds(void *arg0) {
    bzero(M2C_FIELD(arg0, s32 *, 0xC), D_006A59F8->frames);
}
