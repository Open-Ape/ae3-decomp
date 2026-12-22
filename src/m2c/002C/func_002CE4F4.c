#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FC0E8;
extern M2C_UNK D_006FC0F0;

void func_002CE4F4(s32 arg0, void *arg1, s32 arg2) {
    func_002CE3E4(arg1, arg0, &D_006FC0E8, arg2);
    func_002CE3E4(arg1 + 0x10, arg0, &D_006FC0F0, 3);
}
