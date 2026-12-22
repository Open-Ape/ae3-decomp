#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049C148();                  /* extern */
M2C_UNK func_00626C70();                   /* extern */
M2C_UNK func_00627FC0();           /* extern */
extern M2C_UNK *D_00731F10;

void func_0016F4F8(void) {
    u8 sp[0x10];
    s32 temp_t5;

    temp_t5 = M2C_FIELD(D_00731F10, s32 *, -4);
    M2C_FIELD(D_00731F10, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0((u8 *)D_00731F10 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(&D_00731F10);
}
