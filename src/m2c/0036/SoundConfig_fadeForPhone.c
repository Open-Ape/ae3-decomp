#include "common.h"
#include "m2c_macros.h"

/* Keeps the music at the volume for phone calls in this frame; without the call it fades back. */
void SoundConfig_fadeForPhone(void **arg0) {
    M2C_FIELD(M2C_FIELD(*arg0, void **, 0x18), s8 *, 0xC) = 1;
}
