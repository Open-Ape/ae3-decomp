#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003BDD38();   /* extern */
M2C_UNK func_003BDD98();           /* extern */
M2C_UNK func_003BDF40();                 /* extern */
extern M2C_UNK D_0069A480;
extern M2C_UNK D_0069A490;

void func_003B0048(s32 arg0, s32 arg1) {
    u8 sp[0x10];
    func_003BDD98(sp, arg1, &D_0069A490);
    func_003BDD38(sp, sp, &D_0069A480);
    func_003BDF40(arg0, sp);
}
