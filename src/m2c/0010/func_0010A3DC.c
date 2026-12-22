#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_00271764();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00371424();            /* extern */

void func_0010A3DC(void *arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    if (M2C_FIELD(arg0, u8 *, 0x14) == 1) {
        temp_s0 = func_00271764();
        func_0035AB88(sp, M2C_FIELD(arg0, M2C_UNK **, 0x10));
        func_00371424(temp_s0, sp, M2C_FIELD(arg0, s32 *, 4));
    }
}
