#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002BECB0(); /* extern */
extern M2C_UNK D_006F9720;
extern M2C_UNK D_006F9730;
extern M2C_UNK D_006F9740;
extern M2C_UNK D_006F9750;

void func_002BECF4(s32 arg0, s32 arg1) {
    func_002BECB0(arg1, arg0, &D_006F9720, 1);
    func_002BECB0(arg1 + 0x10, arg0, &D_006F9730, 0x3C);
    func_002BECB0(arg1 + 0x20, arg0, &D_006F9740, 1);
    func_002BECB0(arg1 + 0x30, arg0, &D_006F9750, 0x3C);
}
