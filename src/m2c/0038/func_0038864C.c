#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_0035AB88();              /* extern */
s32 func_003713F8();                  /* extern */

s32 func_0038864C(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_002716BC();
    func_0035AB88(sp, arg0);
    return (func_003713F8(temp_s1, sp) & 0xFF) ^ 1;
}
