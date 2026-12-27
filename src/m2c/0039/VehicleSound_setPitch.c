#include "common.h"
#include "m2c_macros.h"

void sound_setPitch(s32, s32);
s32 SHandle_isAlive(s32);

/* Changes the pitch of the playing sound, 4096 is normal; the car raises its engine sound with its speed. */
void VehicleSound_setPitch(void *arg0, s32 arg1) {
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF) {
        sound_setPitch(M2C_FIELD(arg0, s32 *, 0x24), arg1);
    }
}
