#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();        /* extern */
s32 func_0037DFD8();               /* extern */
extern M2C_UNK D_00716D00;
extern M2C_UNK D_00716D10;

void func_005C86B8(void *arg0) {
    u8 sp[0x20];
    u8 temp_t6;

    temp_t6 = M2C_FIELD(arg0, u8 *, 0x459);
    if (temp_t6 != 0) {
        if (temp_t6 == 1) {
            func_0035AB88(sp, &D_00716D00);
            if (func_0037DFD8(arg0 + 0x45C, sp) != 0) {
                M2C_FIELD(arg0, u8 *, 0x459) = 0U;
            }
        }
    } else {
        func_0035AB88(sp, &D_00716D10);
        if (func_0037DFD8(arg0 + 0x45C, sp) != 0) {
            M2C_FIELD(arg0, u8 *, 0x459) = 1U;
        }
    }
}
