#include "common.h"
#include "m2c_macros.h"

void func_005AA80C(void *arg0, void *arg1) {
    s32 *temp_t7;

    temp_t7 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void **, 0x20), s32 **, 0x340);
    if ((M2C_FIELD(arg0, _Bool *, 0x10) != 0) || ((temp_t7 != NULL) && (*temp_t7 == 0))) {
        M2C_FIELD(arg1, f32 *, 0x208) = 0.1f;
        M2C_FIELD(arg1, f32 *, 0x214) = 0.1f;
        M2C_FIELD(arg1, f32 *, 0x20C) = 5.0f;
        M2C_FIELD(arg0, _Bool *, 0x10) = 1;
        M2C_FIELD(arg1, f32 *, 0x218) = 5.0f;
        M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0x40);
        M2C_FIELD(arg1, f32 *, 0x224) = 0.4f;
        M2C_FIELD(arg1, f32 *, 0x204) = -100.0f;
        M2C_FIELD(arg1, f32 *, 0x210) = 100.0f;
        M2C_FIELD(arg1, f32 *, 0x220) = 30.0f;
    }
}
