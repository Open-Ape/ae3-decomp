#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionPlayer_update(s32, f32);
s32 (***playerCamera_findInterface())(M2C_UNK);

/* Moves the motions of all layers of a model on by one frame and notes that the joints have to be calculated again. */
void MotionLayers_update(void *arg0) {
    s32 temp_a0;
    s32 var_s1;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 4) > 0) {
        do {
            temp_a0 = M2C_FIELD(arg0, s32 *, 8) + (var_s1 * 0x160);
            var_s1 += 1;
            MotionPlayer_update(temp_a0, M2C_FIELD(arg0, f32 *, 0xC));
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 4));
    }
    M2C_FIELD(arg0, s8 *, 0x10) = 1;
}
