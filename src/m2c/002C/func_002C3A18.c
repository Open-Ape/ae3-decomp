#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_003713F8();              /* extern */
extern M2C_UNK D_006FA170;

s32 func_002C3A18(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    func_0035AB88(sp, &D_006FA170);
    return func_003713F8(temp_s0, sp);
}
