#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002225EC(s32, s8);                     /* extern */
M2C_UNK func_0022266C(s32, s8);                     /* extern */
M2C_UNK func_002226D0(s32, s8);                     /* extern */
M2C_UNK func_00222734(s32, f32);                    /* extern */
M2C_UNK func_00222824(s32, s8);                     /* extern */
extern u8 D_006E5628;

void func_00221FB8(void *arg0, s32 arg1) {
    u8 temp_t6;
    void *temp_t5;

    temp_t5 = (M2C_FIELD(arg0, s32 *, 4) * 3) + &D_006E5628;
    temp_t6 = M2C_FIELD(temp_t5, u8 *, 0);
    switch (temp_t6) {
    case 0:
        func_00222824(arg1, M2C_FIELD(temp_t5, s8 *, 1));
        return;
    case 1:
        func_00222734(arg1, (f32) (M2C_FIELD(temp_t5, s8 *, 1) * 0x64));
        return;
    case 2:
        func_002225EC(arg1, M2C_FIELD(temp_t5, s8 *, 1));
        return;
    case 3:
        func_002226D0(arg1, M2C_FIELD(temp_t5, s8 *, 1));
        return;
    case 4:
        func_0022266C(arg1, M2C_FIELD(temp_t5, s8 *, 1));
        return;
    default:
        return;
    }
}
