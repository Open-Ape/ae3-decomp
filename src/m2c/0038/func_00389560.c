#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZN18NpcFaceAnimManager3setENS_7NpcTypeEP6Puppetifi(s32, s32, s32, s32, f32); /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C();                     /* extern */
M2C_UNK func_0035AB88();  /* extern */

void func_00389560(s32 arg0, s32 arg1, M2C_UNK *arg2, s32 arg3, f32 fparg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_0025F0CC();
    func_0035AB88(sp, arg2);
    _ZN18NpcFaceAnimManager3setENS_7NpcTypeEP6Puppetifi(arg0, arg1, func_0025F14C(temp_s0, sp), arg3, fparg0);
}
