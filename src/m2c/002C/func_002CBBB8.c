#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002CB9C8(); /* extern */
extern M2C_UNK D_006FBB58;
extern M2C_UNK D_006FBB60;
extern M2C_UNK D_006FBB68;
extern M2C_UNK D_006FBB70;
extern M2C_UNK D_006FBB78;
extern M2C_UNK D_006FBB80;

void func_002CBBB8(s32 arg0, s32 arg1) {
    func_002CB9C8(arg1, arg0, &D_006FBB58, 5);
    func_002CB9C8(arg1 + 0x10, arg0, &D_006FBB60, 5);
    func_002CB9C8(arg1 + 0x20, arg0, &D_006FBB68, 5);
    func_002CB9C8(arg1 + 0x30, arg0, &D_006FBB70, 5);
    func_002CB9C8(arg1 + 0x40, arg0, &D_006FBB78, 5);
    func_002CB9C8(arg1 + 0x50, arg0, &D_006FBB80, 5);
}
