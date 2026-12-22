#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0022235C();       /* extern */
M2C_UNK func_0026FA44();                   /* extern */
s32 func_0029157C();                                /* extern */
M2C_UNK func_00291738();                         /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00362178();                      /* extern */
extern M2C_UNK D_00649910;
extern M2C_UNK D_006E4FB0;

void func_002227B8(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_0029157C();
    func_0026FA44(&D_00649910);
    func_00291738(temp_s0);
    func_0022235C(arg0, 0xB4, 0);
    func_0035AB88(sp, &D_006E4FB0);
    func_00362178(sp);
}
