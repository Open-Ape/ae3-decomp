#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002D9040(); /* extern */
extern M2C_UNK D_006FD748;
extern M2C_UNK D_006FD758;
extern M2C_UNK D_006FD768;
extern M2C_UNK D_006FD778;

void func_002D9270(s32 arg0, s32 arg1) {
    func_002D9040(arg1, arg0, &D_006FD748, 0x10);
    func_002D9040(arg1 + 0x10, arg0, &D_006FD758, 0x10);
    func_002D9040(arg1 + 0x20, arg0, &D_006FD768, 0x10);
    func_002D9040(arg1 + 0x30, arg0, &D_006FD778, 0x10);
}
