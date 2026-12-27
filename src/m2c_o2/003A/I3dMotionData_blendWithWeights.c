#include "common.h"
#include "m2c_macros.h"
s32 I3dMotionTrack_blend(s32, void *, s32, void *, s32, s32, f32, f32, f32);

/* Mixes two motion files at one time each, with a weight of its own for every track. No caller in the game. */
void I3dMotionData_blendWithWeights(void *arg0, s32 arg1, void *arg2, f32 *arg3, s32 arg4, f32 fparg0, f32 fparg1) {
    f32 *var_s2;
    f32 var_f21;
    s32 var_s1;
    s32 var_s3;
    s32 var_s6;
    u16 temp_t7;
    s32 var_s0;
    void *var_s4;
    void *var_s5;

    var_f21 = fparg0;
    var_s4 = arg0;
    var_s5 = arg2;
    temp_t7 = M2C_FIELD(arg0, u16 *, 0x14);
    var_s6 = arg4;
    if (temp_t7 != 0) {
        var_s2 = arg3;
        var_s1 = arg1;
        var_s0 = temp_t7;
        var_s3 = 0;
        do {
            I3dMotionTrack_blend(var_s1, var_s4, M2C_FIELD(var_s4, s32 *, 0x1C) + var_s3, var_s5, M2C_FIELD(var_s5, s32 *, 0x1C) + var_s3, var_s6, var_f21, fparg1, *var_s2++);
            var_s3 += 0xC;
            /* matching device: keep the output pointer move after the track address calculations. */
            __asm__ volatile("" ::: "memory");
            var_s0 -= 1;
            var_s1 += 0x30;
        } while (var_s0 != 0);
    }
}
