#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104470();             /* extern */
M2C_UNK func_0046A50C();                            /* extern */
M2C_UNK func_0046A604();                            /* extern */
M2C_UNK func_0046A704();                            /* extern */
M2C_UNK func_0046A820();                            /* extern */
M2C_UNK func_0046A8A8();                            /* extern */
M2C_UNK func_0046C890();                         /* extern */

void func_0046A428(void *arg0) {
    s32 temp_t7;
    s32 var_t6;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x58);
    switch (temp_t7) {
    case 1:
        func_0046A50C();
        return;
    case 2:
        func_0046A604();
        return;
    case 3:
        func_0046A704();
        return;
    case 4:
        func_0046A820();
        return;
    case 5:
        func_0046A8A8();
        return;
    case 6:
        var_t6 = -1;
        if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
        if (var_t6 == 0) {
            func_0046C890(M2C_FIELD(arg0, s32 *, 0x138));
            func_00104470(arg0, 1);
            return;
        }
    default:
        return;
    }
}
