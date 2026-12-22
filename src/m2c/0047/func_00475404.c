#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010D040(s32);                         /* extern */

void func_00475404(s32 arg0) {
    func_00103DD8(arg0);
    func_0010D040(arg0 + 0x140);
    func_0010D040(arg0 + 0x220);
}
