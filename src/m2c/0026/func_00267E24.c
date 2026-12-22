#include "common.h"
#include "m2c_macros.h"

s32 func_0025F0CC();                                /* extern */
M2C_UNK func_0025F1A4();        /* extern */
M2C_UNK func_0035AB88();              /* extern */

s32 func_00267E24(s32 arg0, void *arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_0025F0CC();
    func_0035AB88(sp, arg1);
    func_0025F1A4(temp_s1, sp, 0);
    return 1;
}
