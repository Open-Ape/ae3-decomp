#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00184F64();              /* extern */
M2C_UNK func_00267F8C();                 /* extern */
M2C_UNK func_00441F40();                      /* extern */

void func_001AC350(void *arg0) {
    u8 sp[0x40];
    if (M2C_FIELD(arg0, s32 *, 0xA4) != 0) {
        func_00441F40(sp);
        func_00184F64(arg0, sp);
        func_00267F8C(M2C_FIELD(arg0, s32 *, 0xA4), sp);
    }
}
