#include "common.h"
#include "m2c_macros.h"

void SoundEffect_setVolume(s32, s32);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);

/* Changes the volume of a running sound effect, 0 to 127; has no effect on sounds with a place in the world, whose
 * volume follows the distance. */
void sound_setVolume(s32 arg0, s32 arg1) {
    if ((SHandle_isAlive(arg0) & 0xFF) != 0) {
        SoundEffect_setVolume(SHandle_h2p(arg0), arg1);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
