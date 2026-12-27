#include "common.h"
#include "m2c_macros.h"
#include "random_range.h"

s32 player_getCostume();
extern M2C_UNK D_00713040;

/* Randomizes the camera angle, height and distance of 50 to 80 units after a catch and selects the genie effect for
 * the magician. */
void SimpleCatch_beginSuccess(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((Random_int(&gameRandom, 0, 2) * 2) - 1);
    M2C_FIELD(arg0, f32 *, 0x60) = randomRange(50.0f, 80.0f);
    M2C_FIELD(arg0, f32 *, 0x64) = randomRange(1.0f, 20.0f);
    M2C_FIELD(arg0, f32 *, 0x5C) = randomRange(-0.5235987f, 0.5235987f);
    M2C_FIELD(arg0, f32 *, 0x54) = randomRange(-1.0471973f, 1.0471973f);
    if (player_getCostume() == 4) {
        M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_00713040;
    }
}
