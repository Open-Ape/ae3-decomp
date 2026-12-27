#include "common.h"
#include "m2c_macros.h"

/* Moves the pattern along the laser line a little in every frame, so that the light looks alive. */
void LaserSight_scrollTexture(void *arg0) {
    f32 temp_f1;
    s32 var_t7;
    void *var_a0;

    var_a0 = arg0;
    var_t7 = 3;
    do {
        temp_f1 = M2C_FIELD(var_a0, f32 *, 0x20) + 0.002f;
        M2C_FIELD(var_a0, f32 *, 0x20) = temp_f1;
        if (temp_f1 > 1.0f) {
            M2C_FIELD(var_a0, f32 *, 0x20) = (f32) (temp_f1 - 2.0f);
        }
        var_t7 -= 1;
        var_a0 += 4;
    } while (var_t7 >= 0);
}
