#include "common.h"
#include "m2c_macros.h"

void sound_setVolume(s32, s32);
s32 SHandle_isAlive(s32);

/* Changes the volume of the playing sound, up to 127; nothing calls it. */
void VehicleSound_setVolume(void *arg0, s32 arg1) {
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF) {
        sound_setVolume(M2C_FIELD(arg0, s32 *, 0x24), arg1);
    }
}
