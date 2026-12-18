#include "common.h"
#include "m2c_macros.h"
s32 func_0029157C(void);

/* matching device: divide by the fixed divisor ten without a zero check. */
void func_002AEC88(void *arg0) {
    /* matching device: align the pair of digits to the original stack slot. */
    u8 digits[2] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f0;
    s32 var_t7;
    u8 *temp_v0;
    u8 temp_t5;
    u8 digit0, digit1;
    void *var_a0;

    temp_v0 = (u8 *)func_0029157C();
    temp_t5 = *temp_v0;
    if (temp_t5 >= 0x63U) {
        digits[1] = 9;
        /* matching device: store the ones digit before the tens digit at the cap. */
        __asm__ volatile("" ::: "memory");
        digits[0] = 9;
    } else {
        digits[0] = (u8) (temp_t5 / 10U);
        digits[1] = (u8) ((u8) *temp_v0 % 10U);
    }
    digit0 = digits[0];
    if ((M2C_FIELD(arg0, u8 *, 0x1C) != digit0) && (M2C_FIELD(arg0, f32 *, 0x20) <= 0.2f)) {
        M2C_FIELD(arg0, f32 *, 0x20) = 1.0f;
    }
    M2C_FIELD(arg0, u8 *, 0x1C) = digit0;
    digit1 = digits[1];
    if ((M2C_FIELD(arg0, u8 *, 0x1D) != digit1) && (M2C_FIELD(arg0, f32 *, 0x24) <= 0.2f)) {
        M2C_FIELD(arg0, f32 *, 0x24) = 1.0f;
    }
    M2C_FIELD(arg0, u8 *, 0x1D) = digit1;
    temp_f1 = M2C_FIELD(arg0, f32 *, 8);
    if (temp_f1 <= 240.0f) {
        M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f1 + 1.0f);
    } else {
        if (M2C_FIELD(arg0, u8 *, 4) != 0) {
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xC);
            var_f0 = M2C_FIELD(arg0, f32 *, 0x10) - 1.0f;
            if (!(var_f0 <= temp_f1_2)) {
                var_f0 = temp_f1_2 + 1.0f;
            }
        } else {
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xC);
            var_f0 = 0.0f;
            if (temp_f1_3 <= 0.0f) {
                M2C_FIELD(arg0, f32 *, 8) = 0.0f;
                M2C_FIELD(arg0, u8 *, 4) = 1U;
            } else {
                var_f0 = temp_f1_3 - 1.0f;
            }
        }
        M2C_FIELD(arg0, f32 *, 0xC) = var_f0;
    }
    var_a0 = arg0;
    var_t7 = 1;
    do {
        temp_f0 = M2C_FIELD(var_a0, f32 *, 0x20) * 0.64f;
        M2C_FIELD(var_a0, f32 *, 0x20) = temp_f0;
        if (temp_f0 <= 0.0f) {
            M2C_FIELD(var_a0, f32 *, 0x20) = 0.0f;
        }
        var_t7 -= 1;
        var_a0 += 4;
    } while (var_t7 >= 0);
}
