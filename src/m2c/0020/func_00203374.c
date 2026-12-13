#include "common.h"
#include "m2c_macros.h"
s32 func_0035E4AC();
s32 func_0035E678();
f32 func_003679A4(s32, f32);
extern void *D_006477E8;
extern s32 D_006981A8;

void func_00203374(void)
{
    s32 temp_t7;
    s32 var_a1;
    void *temp_s0;

    temp_t7 = M2C_FIELD(D_006477E8, s32 *, 0x48);
    if (temp_t7 >= 0) {
        func_0035E4AC(temp_t7);
        temp_s0 = D_006477E8;
        var_a1 = 0;
        if ((u32)(M2C_FIELD(temp_s0, s32 *, 4) - 6) < 2U) {
            if (M2C_FIELD(temp_s0, s32 *, 0x48) >= 0) {
                func_0035E678(M2C_FIELD(temp_s0, s32 *, 0x48), var_a1);
            }
        } else if (M2C_FIELD(temp_s0, s32 *, 0x48) >= 0) {
            var_a1 = (s32)(func_003679A4(D_006981A8, 1.0f) * 100.0f);
            func_0035E678(M2C_FIELD(temp_s0, s32 *, 0x48), var_a1);
        }
    }
}
