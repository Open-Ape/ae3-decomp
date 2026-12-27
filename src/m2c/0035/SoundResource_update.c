#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_ImplResource_update(s32);

/* Moves the loading of this set of sounds on; called once per frame for every set. */
void SoundResource_update(s32 *arg0) {
    sound_ImplResource_update(*arg0);
}
