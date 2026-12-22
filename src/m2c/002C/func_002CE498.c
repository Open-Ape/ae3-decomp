#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FC0D0;
extern M2C_UNK D_006FC0D8;

void func_002CE498(s32 arg0, void *arg1) {
    func_002CE3E4(arg1, arg0, &D_006FC0D0, 0x10);
    func_002CE3E4(arg1 + 0x10, arg0, &D_006FC0D8, 0x10);
}
