#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0022235C();       /* extern */
M2C_UNK func_0026FA1C();              /* extern */
s32 func_0029157C();                                /* extern */
M2C_UNK func_0029164C();                    /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00362178();                      /* extern */
extern M2C_UNK D_00649910;
extern M2C_UNK D_006E4F78;

void func_002225EC(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_0029157C();
    func_0026FA1C(&D_00649910, arg1);
    func_0029164C(temp_s0, arg1);
    func_0022235C(arg0, 0xB4, 0);
    func_0035AB88(sp, &D_006E4F78);
    func_00362178(sp);
}
