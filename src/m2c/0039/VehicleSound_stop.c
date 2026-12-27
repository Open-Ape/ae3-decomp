#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32);

/* Ends the sound if it is still playing; called before another sound is chosen and when the player leaves the car. */
void VehicleSound_stop(void *arg0) {
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF) {
        sound_stop(M2C_FIELD(arg0, s32 *, 0x24), 1);
    }
}
