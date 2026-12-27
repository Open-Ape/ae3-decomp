#include "common.h"
#include "m2c_macros.h"
#include "random_range.h"

/* Randomizes the camera angle, tilt, height and distance of 50 to 60 units for the scene in which the player is caught. */
void PlayerCaught_beginSuccess(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((Random_int(&gameRandom, 0, 2) * 2) - 1);
    M2C_FIELD(arg0, f32 *, 0x60) = randomRange(50.0f, 60.0f);
    M2C_FIELD(arg0, f32 *, 0x64) = randomRange(1.0f, 20.0f);
    M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-0.5235987f, 0.5235987f);
    M2C_FIELD(arg0, f32 *, 0x54) = randomRange(-1.0471973f, 1.0471973f);
}
