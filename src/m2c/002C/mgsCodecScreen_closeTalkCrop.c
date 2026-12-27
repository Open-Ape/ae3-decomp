#include "common.h"
#include "m2c_macros.h"

void Layout_setPictureFrame(s32, s32, f32);

/* Lets the bar for the spoken text disappear, one frame per call; returns 1 when it is closed. */
s32 mgsCodecScreen_closeTalkCrop(s32 arg0, void *arg1) {
    s32 temp_t7;
    s32 var_s1;
    s32 var_v0;
    void *var_s0;

    var_s0 = arg1;
    var_s1 = 6;
    Layout_setPictureFrame(arg0, M2C_FIELD(arg1, s32 *, 0), (f32) M2C_FIELD(arg1, s32 *, 8));
    temp_t7 = M2C_FIELD(var_s0, s32 *, 8) + 1;
    M2C_FIELD(var_s0, s32 *, 8) = temp_t7;
    var_v0 = 1;
    if (temp_t7 > var_s1) {
        M2C_FIELD(var_s0, s32 *, 8) = var_s1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
