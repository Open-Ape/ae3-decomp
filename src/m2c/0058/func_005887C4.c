#include "common.h"
#include "m2c_macros.h"

s32 func_00343800();
s32 func_003439A0();
f32 func_00345160();
void *func_0058894C();

/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void *func_005887C4(void *arg0) {
    f32 temp_f0;
    s32 var_t7;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00343800(temp_s0) != 0) {
        if (M2C_FIELD(temp_s0, s32 *, 0x84C) == 2) {
            goto block_2;
        }
    } else {
block_2:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s32 *, 0xD4) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x3C) > 0) {
        if (!(func_00345160(temp_s0) >= 0.9f)) {
            goto block_14;
        }
        var_t7 = M2C_FIELD(arg0, s32 *, 0x3C) + 1;
        goto block_8;
    }
block_14:
    var_t7 = 1;
    if (func_003439A0(temp_s0, 3) == 0) {
        M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    } else {
block_8:
        M2C_FIELD(arg0, s32 *, 0x3C) = var_t7;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x38);
    (*M2C_FIELD(temp_a0, void (***)(void *), 0x50))(temp_a0 + 0x50);
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x38);
    temp_a0_2 = M2C_FIELD(temp_s0_2, void **, 4);
    temp_f0 = M2C_FIELD(temp_s0_2, f32 *, 0xD0) - M2C_FIELD(temp_a0_2, f32 *, 0x460);
    M2C_FIELD(temp_s0_2, f32 *, 0xD0) = temp_f0;
    if (temp_f0 > 0.0f) {
        if (func_00343800(temp_a0_2) == 0) {
            M2C_FIELD(temp_s0_2, f32 *, 0xD0) = EE_fminn((f32) M2C_FIELD(temp_s0_2, f32 *, 0xD0), 0.2f);
        }
    }
    return func_0058894C(arg0);
}
