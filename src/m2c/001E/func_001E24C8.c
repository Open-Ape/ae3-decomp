#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s128 func_0044BD3C(f32, f32, f32, f32);
void *_Znwj(M2C_UNK);                               /* extern */

void func_001E24C8(void **arg0) {
    f32 temp_f12;
    s128 temp_t7;
    s128 temp_v0_2;
    s128 temp_v0_3;
    void *temp_v0;

    temp_v0 = _Znwj(0x50);
    temp_t7 = m2c_ee_ppacw_bits(1.0f, 1.0f);
    M2C_FIELD(temp_v0, s128 *, 0) = m2c_ee_ppacw(temp_t7, temp_t7);
    temp_v0_2 = func_0044BD3C(1.0f, 1.0f, 1.0f, 1.0f);
    M2C_FIELD(temp_v0, f32 *, 0x24) = 0.0f;
    M2C_FIELD(temp_v0, s128 *, 0x10) = temp_v0_2;
    temp_f12 = M2C_FIELD(temp_v0, f32 *, 0x24);
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
    temp_v0_3 = func_0044BD3C(temp_f12, temp_f12, temp_f12, temp_f12);
    *arg0 = temp_v0;
    M2C_FIELD(temp_v0, f32 *, 0x40) = 1.0f;
    M2C_FIELD(temp_v0, s128 *, 0x30) = temp_v0_3;
}
