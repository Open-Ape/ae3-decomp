#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern f32 game_pictureTime;

/* Counts down the hit window each frame and clears both the timer and accumulated amount when the timer falls below
 * zero. */
s32 PowerLoaderHitLevel_update(void *arg0) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 8) - game_pictureTime;
    M2C_FIELD(arg0, f32 *, 8) = temp_f0;
    if (temp_f0 < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
        M2C_FIELD(arg0, f32 *, 8) = 0.0f;
    }
    return 0;
}
