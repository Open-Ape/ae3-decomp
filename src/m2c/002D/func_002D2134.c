#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002D207C(); /* extern */
extern M2C_UNK D_006FCA88;
extern M2C_UNK D_006FCA98;
extern M2C_UNK D_006FCAA8;
extern M2C_UNK D_006FCAB8;
extern M2C_UNK D_006FCAC8;

void func_002D2134(s32 arg0, s32 arg1) {
    func_002D207C(arg1, arg0, &D_006FCA88, 0xF);
    func_002D207C(arg1 + 0x10, arg0, &D_006FCA98, 0xF);
    func_002D207C(arg1 + 0x20, arg0, &D_006FCAA8, 0xF);
    func_002D207C(arg1 + 0x30, arg0, &D_006FCAB8, 0xF);
    func_002D207C(arg1 + 0x40, arg0, &D_006FCAC8, 0xF);
}
