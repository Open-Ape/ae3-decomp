#include "common.h"
#include "m2c_macros.h"

s32 func_002410F8();                                /* extern */
M2C_UNK func_002411E4();                 /* extern */
M2C_UNK func_0035AB88();           /* extern */
extern M2C_UNK D_006C2500;

void func_00487A74(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002410F8();
    func_0035AB88(sp, &D_006C2500);
    func_002411E4(temp_s0, sp);
}
