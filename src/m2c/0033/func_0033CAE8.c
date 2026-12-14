#include "common.h"
#include "m2c_macros.h"

void func_0033CAE8(void *arg0, void *arg1) {
    f32 var_f0;
    f32 var_f3;
    s32 temp_t6;
    s32 var_t5;

    temp_t6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s32 *, 0x840);
    if (temp_t6 != 0xE) {
        var_t5 = 0;
        if (temp_t6 != 7) {
            var_t5 = temp_t6 != 1;
        }
        var_f3 = 10.0f;
        if (var_t5 == 0) {
            var_f3 = 12.0f;
        }
        var_f0 = 12.0f;
        if (var_t5 == 0) {
            var_f0 = 15.0f;
        }
        M2C_FIELD(arg1, f32 *, 0x210) = var_f0;
        M2C_FIELD(arg1, f32 *, 0x204) = var_f3;
        M2C_FIELD(arg1, f32 *, 0x208) = 0.1f;
        M2C_FIELD(arg1, f32 *, 0x214) = 0.1f;
        M2C_FIELD(arg1, f32 *, 0x20C) = 0.2f;
        M2C_FIELD(arg1, f32 *, 0x218) = 0.2f;
        M2C_FIELD(arg1, f32 *, 0x224) = 0.5f;
        M2C_FIELD(arg1, f32 *, 0x220) = 40.0f;
    }
}
