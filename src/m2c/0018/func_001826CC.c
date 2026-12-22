#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00185B5C();                 /* extern */
M2C_UNK func_00267F8C();                 /* extern */
M2C_UNK func_00441F40();                      /* extern */

void func_001826CC(void *arg0) {
    u8 sp[0x40];
    func_00441F40(sp);
    func_00185B5C(arg0 + 0x10, sp);
    func_00267F8C(M2C_FIELD(arg0, s32 *, 0x204), sp);
}
