#include "common.h"
#include "m2c_macros.h"

void *func_00344D90(void *);
extern f32 D_00635484;

void func_00326CF0(void *arg0) {
    void *temp_v0;

    temp_v0 = func_00344D90(M2C_FIELD(arg0, void **, 4));
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = (s32) (D_00635484 * 4.4999986f * 0.016666666f);
    if (M2C_FIELD(arg0, s32 *, 0xB0) >= 0) {
        M2C_FIELD(arg0, s32 *, 0xB0) = -1;
        M2C_FIELD(arg0, s128 *, 0xA0) = 0;
        M2C_FIELD(M2C_FIELD(temp_v0, void **, 8), s8 *, 0x2B0) = 0;
    }
}
