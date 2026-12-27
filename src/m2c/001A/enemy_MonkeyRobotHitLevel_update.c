#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern f32 game_pictureTime;

/* Counts down the hit window in seconds and clears the accumulated damage when the timer falls below zero. */
s32 enemy_MonkeyRobotHitLevel_update(void *arg0) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC) - game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f0;
    if (temp_f0 < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    }
    return 0;
}
