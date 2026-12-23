#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();
M2C_UNK func_0010B094(s32, M2C_UNK);
M2C_UNK func_0010CD9C(s32);

void boss_White_onKill(s32 arg0) {
    func_00103DD8(arg0);
    func_0010CD9C(arg0 + 0x420);
    func_0010CD9C(arg0 + 0x580);
    func_0010B094(arg0 + 0x600, 0);
}
