#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_0049C148();                      /* extern */
M2C_UNK func_00626C70();                   /* extern */
M2C_UNK func_00626D48();              /* extern */
extern s32 D_006AD688;

void func_001EE4D0(s32 **arg0) {
    u8 sp[0x10];
    s32 **temp_s0;

    M2C_FIELD(arg0, s32 **, 0) = &D_006AD688;
    temp_s0 = M2C_FIELD(arg0, s32 ***, 4);
    if (temp_s0 != NULL) {
        func_00626D48((s8 *)*temp_s0 - 0xC, sp);
        func_00626C70(sp);
        func_0049C148(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0041A3B0(arg0);
}
