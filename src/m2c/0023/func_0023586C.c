#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_00371424();            /* extern */

void func_0023586C(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s2;

    temp_s2 = func_002716BC();
    func_002357E0(sp, arg0);
    func_00371424(temp_s2, sp, arg1);
}
