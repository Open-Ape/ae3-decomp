#include "common.h"
#include "m2c_macros.h"

void (**filmSave_getInstance(M2C_UNK))();

/* Forgets which frame was heard last, so that the sounds of a film play again from its first frame. */
void studioKeeper_restartSounds(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = -1;
}
