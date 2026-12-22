#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00378100();          /* extern */
M2C_UNK func_003781D0();             /* extern */
s32 func_0037A8AC();                             /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006B6860;
extern M2C_UNK D_0071B360;

void func_00605A54(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    M2C_UNK **temp_s0;

    if (func_0037A8AC(arg1) != 0) {
        temp_s0 = func_0041B800(0x40);
        func_0035AB88(sp, &D_0071B360);
        func_00378100(temp_s0, sp);
        *temp_s0 = &D_006B6860;
        func_003781D0(arg0, temp_s0);
    }
}
