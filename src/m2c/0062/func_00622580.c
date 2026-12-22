#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004157B8();                            /* extern */
s32 *func_006223A0(s32, u32);                       /* extern */
u32 func_006223B0(s32);                             /* extern */
extern u32 D_0072D618;

s32 func_00622580(void **arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    u32 temp_s1;

    temp_s1 = D_0072D618;
    temp_s0_2 = M2C_FIELD(*arg0, s32 *, 4);
    temp_s0 = *func_006223A0(temp_s0_2, temp_s1);
    if ((temp_s0 == 0) || (temp_s1 >= func_006223B0(temp_s0_2))) {
        func_004157B8();
    }
    return temp_s0;
}
