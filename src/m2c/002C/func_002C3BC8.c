#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_00371424();         /* extern */
extern M2C_UNK D_006FA1A0;

void func_002C3BC8(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    func_0035AB88(sp, &D_006FA1A0);
    func_00371424(temp_s0, sp, arg0);
}
