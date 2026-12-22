#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C1998(); /* extern */
extern M2C_UNK D_006F9CD8;
extern M2C_UNK D_006F9CE0;
extern M2C_UNK D_006F9CE8;
extern M2C_UNK D_006F9CF0;
extern M2C_UNK D_006F9CF8;
extern M2C_UNK D_006F9D00;

void func_002C1B6C(s32 arg0, s32 arg1) {
    func_002C1998(arg1, arg0, &D_006F9CD8, 0xF);
    func_002C1998(arg1 + 0x10, arg0, &D_006F9CE0, 0xF);
    func_002C1998(arg1 + 0x20, arg0, &D_006F9CE8, 0xF);
    func_002C1998(arg1 + 0x30, arg0, &D_006F9CF0, 0xF);
    func_002C1998(arg1 + 0x40, arg0, &D_006F9CF8, 0xF);
    func_002C1998(arg1 + 0x50, arg0, &D_006F9D00, 0xF);
}
