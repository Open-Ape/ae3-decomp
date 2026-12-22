#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FCA50;
extern M2C_UNK D_006FCA60;
extern M2C_UNK D_006FCA70;

void func_002D20C0(s32 arg0, void *arg1) {
    func_002D207C(arg1, arg0, &D_006FCA50, 0x14);
    func_002D207C(arg1 + 0x10, arg0, &D_006FCA60, 0x14);
    func_002D207C(arg1 + 0x20, arg0, &D_006FCA70, 0x14);
}
