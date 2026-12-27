/* matching device: -fno-strict-aliasing keeps the input array loads in loop order. */
#include "common.h"
#include "m2c_macros.h"
s32 I3dMotionTrack_blend(s32, void *, s32, void *, s32, s32, f32, f32, f32);

/* Mixes two motion files, where each track has its own two times and its own weight. No caller in the game. */
void I3dMotionData_blendAtTimesWithWeights(void *arg0, s32 arg1, f32 *arg2, void *arg3, f32 *arg4, f32 *arg5, s32 arg6) {
    f32 *sp0;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f14;
    f32 *var_fp;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s5;
    f32 *var_s7;
    /* matching device: preserve the loop input register. */
    register u32 var_s6 asm("s6");
    void *var_s3;
    void *var_s4;

    var_s3 = arg0;
    var_s2 = 0;
    var_s4 = arg3;
    var_s5 = arg6;
    var_s7 = arg5;
    var_fp = arg4;
    var_s6 = M2C_FIELD(var_s3, u16 *, 0x14);
    sp0 = arg2;
    __asm__("" : "+r"(var_s6));
    if (var_s6 != 0) {
        var_s0 = arg1;
        var_s1 = 0;
        do {
            s32 index = var_s2;
            ++var_s2;
            temp_f12 = sp0[index];
            temp_f13 = var_fp[index];
            temp_f14 = var_s7[index];
            I3dMotionTrack_blend(var_s0, var_s3, M2C_FIELD(var_s3, s32 *, 0x1C) + var_s1, var_s4, M2C_FIELD(var_s4, s32 *, 0x1C) + var_s1, var_s5, temp_f12, temp_f13, temp_f14);
            var_s1 += 0xC;
            var_s0 += 0x30;
        } while (var_s2 < (s32) var_s6);
    }
}
