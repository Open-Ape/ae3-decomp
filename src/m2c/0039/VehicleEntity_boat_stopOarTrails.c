#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive(s32);
M2C_UNK EffectHandle_stop(s32, M2C_UNK);

/* Ends the water trails of both oars at once; called when the player leaves the boat. */
void VehicleEntity_boat_stopOarTrails(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = arg0 + 0xB20;
    temp_s1 = arg0 + 0xB24;
    if (EffectHandle_isAlive(temp_s0) != 0) {
        EffectHandle_stop(temp_s0, 3);
    }
    if (EffectHandle_isAlive(temp_s1) != 0) {
        EffectHandle_stop(temp_s1, 3);
    }
}
