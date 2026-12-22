#include "common.h"
#include "m2c_macros.h"

void func_003831B8();                               /* static */
extern f32 D_00635488;

void func_0038302C(void **arg0) {
    s32 temp_t6;
    void *temp_t5;

    temp_t5 = *arg0;
    temp_t6 = M2C_FIELD(temp_t5, s32 *, 0) + 1;
    M2C_FIELD(temp_t5, s32 *, 0) = temp_t6;
    M2C_FIELD(temp_t5, f32 *, 4) = (f32) (M2C_FIELD(temp_t5, f32 *, 4) + D_00635488);
    if (temp_t6 == 0xA) {
        func_003831B8();
    }
}
