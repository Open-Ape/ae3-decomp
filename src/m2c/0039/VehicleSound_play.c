#include "common.h"
#include "m2c_macros.h"

s32 sound_play(void *);
s32 SHandle_isAlive(s32);

/* Starts the stored sound without a place in the world; normally it does nothing while the sound is still playing. */
void VehicleSound_play(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x20) == 0) || !(SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF)) {
        M2C_FIELD(arg0, s32 *, 0x24) = sound_play(arg0);
    }
}
