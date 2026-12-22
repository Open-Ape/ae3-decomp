#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002D207C(); /* extern */
extern M2C_UNK D_006FCC50;
extern M2C_UNK D_006FCC58;
extern M2C_UNK D_006FCC60;
extern M2C_UNK D_006FCC68;
extern M2C_UNK D_006FCC70;
extern M2C_UNK D_006FCC78;

void func_002D2548(s32 arg0, s32 arg1) {
    func_002D207C(arg1, arg0, &D_006FCC50, 5);
    func_002D207C(arg1 + 0x10, arg0, &D_006FCC58, 5);
    func_002D207C(arg1 + 0x20, arg0, &D_006FCC60, 5);
    func_002D207C(arg1 + 0x30, arg0, &D_006FCC68, 5);
    func_002D207C(arg1 + 0x40, arg0, &D_006FCC70, 5);
    func_002D207C(arg1 + 0x50, arg0, &D_006FCC78, 5);
}
