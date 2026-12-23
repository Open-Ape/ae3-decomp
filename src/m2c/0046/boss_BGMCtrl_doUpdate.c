#include "common.h"
#include "m2c_macros.h"

void boss_BGMCtrl_doUpdate(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f3;

    temp_f3 = M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(arg0, s8 *, 0x12A) = 0;
    if (temp_f3 > 0.0f) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x120);
        temp_f0_2 = temp_f3 - temp_f0;
        M2C_FIELD(arg0, f32 *, 0x134) = temp_f0_2;
        M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (M2C_FIELD(arg0, f32 *, 0x12C) + (M2C_FIELD(arg0, f32 *, 0x138) * temp_f0));
        if (temp_f0_2 < 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x134) = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
        }
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x120));
}
