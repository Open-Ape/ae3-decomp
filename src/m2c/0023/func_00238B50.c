#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0042B21C();               /* extern */
s32 func_004F2AD4();  /* extern */
extern M2C_UNK *D_006490C0;

void func_00238B50(s32 arg0) {
    s32 sp;
    M2C_UNK *temp_s0;
    s32 temp_t7;
    s32 temp_v0;
    s32 temp_v0_2;

    sp = arg0;
    temp_s0 = D_006490C0;
    temp_v0 = func_004F2AD4(M2C_FIELD(temp_s0, s32 *, 8), M2C_FIELD(temp_s0, s32 *, 0xC), &sp, 0);
    temp_t7 = M2C_FIELD(temp_s0, s32 *, 0xC);
    temp_v0_2 = temp_v0 + 4;
    if (temp_v0_2 != temp_t7) {
        func_0042B21C(temp_v0, temp_v0_2, temp_t7 - temp_v0_2);
    }
    M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) (M2C_FIELD(temp_s0, s32 *, 0xC) - 4);
}
