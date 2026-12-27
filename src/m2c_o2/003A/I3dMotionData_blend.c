#include "common.h"
#include "m2c_macros.h"
M2C_UNK I3dMotionTrack_blend(s32, void *, s32, void *, s32, s32, f32, f32, f32);

/* Mixes two motion files with the same tracks into an array of postures, each at one time; the weight is the share of
 * the first. No caller. */
void I3dMotionData_blend(void *arg0, s32 arg1, void *arg2, s32 arg3, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    s32 temp_a2;
    s32 temp_a4;
    s32 var_s1;
    s32 var_s2;
    s32 var_s5;
    u16 temp_t7;
    s32 var_s0;
    void *var_s3;
    void *var_s4;

    var_f22 = fparg0;
    var_f21 = fparg1;
    var_f20 = fparg2;
    var_s3 = arg0;
    var_s4 = arg2;
    temp_t7 = M2C_FIELD(arg0, u16 *, 0x14);
    var_s5 = arg3;
    if (temp_t7 != 0) {
        var_s1 = arg1;
        var_s0 = temp_t7;
        var_s2 = 0;
        do {
            temp_a2 = M2C_FIELD(var_s3, s32 *, 0x1C) + var_s2;
            temp_a4 = M2C_FIELD(var_s4, s32 *, 0x1C) + var_s2;
            var_s2 += 0xC;
            I3dMotionTrack_blend(var_s1, var_s3, temp_a2, var_s4, temp_a4, var_s5, var_f22, var_f21, var_f20);
            var_s0 -= 1;
            var_s1 += 0x30;
        } while (var_s0 != 0);
    }
}
