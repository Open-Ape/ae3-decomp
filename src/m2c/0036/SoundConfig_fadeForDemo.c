#include "common.h"
#include "m2c_macros.h"

/* Keeps the music at the volume for film scenes in this frame; without the call it fades back. */
void SoundConfig_fadeForDemo(void **arg0) {
    M2C_FIELD(M2C_FIELD(*arg0, void **, 0x14), s8 *, 0xC) = 1;
}
