#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002CE3E4(); /* extern */
extern M2C_UNK D_006FC108;
extern M2C_UNK D_006FC110;
extern M2C_UNK D_006FC118;
extern M2C_UNK D_006FC120;
extern M2C_UNK D_006FC128;
extern M2C_UNK D_006FC130;

void func_002CE57C(s32 arg0, s32 arg1) {
    func_002CE3E4(arg1, arg0, &D_006FC108, 0xF);
    func_002CE3E4(arg1 + 0x10, arg0, &D_006FC110, 0xF);
    func_002CE3E4(arg1 + 0x20, arg0, &D_006FC118, 0xF);
    func_002CE3E4(arg1 + 0x30, arg0, &D_006FC120, 0xF);
    func_002CE3E4(arg1 + 0x40, arg0, &D_006FC128, 0xF);
    func_002CE3E4(arg1 + 0x50, arg0, &D_006FC130, 0xF);
}
