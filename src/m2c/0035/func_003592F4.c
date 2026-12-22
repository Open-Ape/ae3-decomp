#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                       /* extern */
M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */
extern void *D_00697D28;

void func_003592F4(void) {
    u8 sp[0x10];
    s32 *temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(D_00697D28, void **, 8), s32 **, 0x12C);
    if (temp_s0 != NULL) {
        func_00626D48(*temp_s0 - 0xC, sp);
        func_00626C70(sp);
        func_00626C68(temp_s0);
        func_0041A3B0(temp_s0);
        M2C_FIELD(M2C_FIELD(D_00697D28, void **, 8), s32 *, 0x12C) = 0;
    }
    func_00358FB0(D_00697D28);
}
