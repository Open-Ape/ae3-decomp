#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(s32, f32);

/* Advances the time since the last touch of the player and the time of the shaking. */
void EscalatorPlugin_update(s32 arg0) {
    Timer_advance(arg0 + 8, 1.0f);
    Timer_advance(arg0 + 0xC, 1.0f);
}
