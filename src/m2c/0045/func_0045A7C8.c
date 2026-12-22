#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002460A0();                 /* extern */
M2C_UNK func_00267F8C();                 /* extern */
s32 func_00268A50();                             /* extern */

void func_0045A7C8(void *arg0) {
    u8 sp[0x40];
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *, void *), 0x2C)(sp, arg0);
    func_00267F8C(M2C_FIELD(arg0, s32 *, 0x124), sp);
    func_002460A0(func_00268A50(M2C_FIELD(arg0, s32 *, 0x124)), arg0);
}
