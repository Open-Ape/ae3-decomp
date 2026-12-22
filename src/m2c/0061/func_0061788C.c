#include "common.h"

s32 func_00271764();                                /* extern */
void func_0035AB88(void *, s32);
s32 func_003713F8();                     /* extern */
s32 func_003E5C70();                    /* extern */
void func_003E6190(s32, u8);

s32 func_0061788C(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_00271764();
    func_0035AB88(sp, func_003E5C70(arg1, 1));
    func_003E6190(arg1, func_003713F8(temp_s0, sp));
    return 1;
}
