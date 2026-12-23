#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0022235C();
M2C_UNK func_0026FA1C();
s32 func_0029157C();
M2C_UNK func_0029164C();
M2C_UNK Octaword_fromText();
M2C_UNK func_00362178();
extern M2C_UNK D_00649910;
extern M2C_UNK D_006E4F78;

void func_002225EC(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_0029157C();
    func_0026FA1C(&D_00649910, arg1);
    func_0029164C(temp_s0, arg1);
    func_0022235C(arg0, 0xB4, 0);
    Octaword_fromText(sp, &D_006E4F78);
    func_00362178(sp);
}
