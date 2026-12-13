#include "common.h"
#include "m2c_macros.h"

extern u32 D_00649DC4;

void func_00253F7C(void **arg0) {
    void *temp_t5;

    temp_t5 = *arg0;
    M2C_FIELD(temp_t5, f32 *, 0x30) = 1792.0f;
    M2C_FIELD(temp_t5, f32 *, 0x34) = (f32) (0x800 - ((s32) (D_00649DC4 + ((u32) D_00649DC4 >> 0x1F)) >> 1));
}
