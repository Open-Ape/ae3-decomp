#include "common.h"
#include "m2c_macros.h"
s32 func_00428B40(s32);
void func_0038D9CC();
void func_0038DBF8(s32, f32, u8);
void func_0038F10C(s32, f32);
void func_0038F560(s32, f32);
void func_0038F858(s32, f32, f32, f32);

void func_00537FDC(s32 *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f20;
    f32 temp_f23;
    f32 var_f21;
    s32 *var_s0;
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;
    s32 var_s1;
    s32 var_t7_3;
    s32 var_v0;

    var_s0 = arg0;
    var_s1 = 0;
    do {
        temp_f23 = (f32) var_s1;
        var_f21 = (temp_f23 * 11.999999f) + (f32) M2C_FIELD(arg0, s32 *, 0x14);
        if (var_f21 >= 60.0f) {
            var_f21 -= 60.0f;
        }
        temp_f20 = var_f21 * fparg1;
        func_0038D9CC(*var_s0, 8);
        func_0038F10C(*var_s0, temp_f20);
        func_0038F858(*var_s0, temp_f20, 1.0f, 1.0f);
        func_0038F560(*var_s0, temp_f23);
        var_v0 = (s32) var_f21;
        if (var_f21 > 30.0f)
            var_v0 = func_00428B40((s32) (var_f21 - 60.0f));
        if (var_v0 < 6) {
            func_0038DBF8(*var_s0, (30 - var_v0) * fparg0 * 0.026666665f + 0.2f, 0);
        } else {
            func_0038DBF8(*var_s0, (30 - var_v0) * fparg0 * 0.013333333f + 0.2f, 0);
        }
        var_s1++;
        var_s0++;
    } while (var_s1 < 5);
    if (M2C_FIELD(arg0, u8 *, 0x1C) != 0) {
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x14);
        if (M2C_FIELD(arg0, u8 *, 0x1D) != 0) {
            temp_t7 = temp_t6 + 1;
            M2C_FIELD(arg0, s32 *, 0x14) = temp_t7;
            if (temp_t7 >= 0x3C) {
                var_t7_3 = temp_t6 - 0x3B;
                /* matching device: keep var_t7_3 live here. */
                __asm__ volatile("" : : "r"(var_t7_3));
                goto block_12;
            }
        } else {
            temp_t7_2 = temp_t6 - 1;
            M2C_FIELD(arg0, s32 *, 0x14) = temp_t7_2;
            if (temp_t7_2 <= 0) {
                var_t7_3 = temp_t6 + 0x3B;
block_12:
                M2C_FIELD(arg0, s32 *, 0x14) = var_t7_3;
            }
        }
        temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x18) - 1;
        M2C_FIELD(arg0, s32 *, 0x18) = temp_t7_3;
        if (temp_t7_3 <= 0) {
            M2C_FIELD(arg0, u8 *, 0x1C) = 0U;
        }
    }
}
