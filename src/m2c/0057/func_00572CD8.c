#include "common.h"
#include "m2c_macros.h"

void func_0036252C(void *, s128, s32, s32, f32, s32, s32, s32);

void func_00572CD8(void *arg0, f32 fparg0, f32 fparg1) {
    f32 temp_f0;
    s32 temp_t5;
    void *temp_t6;
    void *temp_t7;

loop_1:
    temp_t6 = M2C_FIELD(arg0, void **, 4);
    temp_t5 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_t5 < M2C_FIELD(temp_t6, s32 *, 0x14)) {
        temp_t7 = M2C_FIELD(temp_t6, u8 **, 0x10) + (temp_t5 * 0x30);
        temp_f0 = M2C_FIELD(temp_t7, f32 *, 0x20);
        if ((fparg0 <= temp_f0) && (temp_f0 < fparg1)) {
            func_0036252C(temp_t7, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s128 *, 0x40), 0x40, 0x40, 1.0f, 0, 0, 0);
            M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + 1);
            goto loop_1;
        }
    }
}
