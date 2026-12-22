#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
s8 func_003713F8();                      /* extern */
extern s8 D_0063F934;
extern M2C_UNK D_006DBBF0;

void func_001E94D0(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    func_0035AB88(sp, &D_006DBBF0);
    D_0063F934 = func_003713F8(temp_s0, sp);
}
