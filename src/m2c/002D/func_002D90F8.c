#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002D9040(); /* extern */
extern M2C_UNK D_006FD6A0;
extern M2C_UNK D_006FD6B0;
extern M2C_UNK D_006FD6B8;
extern M2C_UNK D_006FD6C8;
extern M2C_UNK D_006FD6D8;
extern M2C_UNK D_006FD6E8;
extern M2C_UNK D_006FD6F8;

void func_002D90F8(s32 arg0, s32 arg1) {
    func_002D9040(arg1, arg0, &D_006FD6A0, 0x1E);
    func_002D9040(arg1 + 0x10, arg0, &D_006FD6B0, 0x1E);
    func_002D9040(arg1 + 0x20, arg0, &D_006FD6B8, 0x1E);
    func_002D9040(arg1 + 0x30, arg0, &D_006FD6C8, 0x1E);
    func_002D9040(arg1 + 0x40, arg0, &D_006FD6D8, 0x1E);
    func_002D9040(arg1 + 0x50, arg0, &D_006FD6E8, 0x1E);
    func_002D9040(arg1 + 0x60, arg0, &D_006FD6F8, 0x1E);
}
