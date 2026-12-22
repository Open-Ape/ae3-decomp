#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
s32 func_003713F8();                     /* extern */
extern s32 D_00649DC8;
extern M2C_UNK D_006EE100;

void func_00283EA8(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    func_0035AB88(sp, &D_006EE100);
    if (func_003713F8(temp_s0, sp) & 0xFF) {
        D_00649DC8 = 1;
    } else {
        D_00649DC8 = 0;
    }
}
