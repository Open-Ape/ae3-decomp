#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00403118(M2C_UNK *);
s32 *func_00403410(s32);
s32 DIntr();
M2C_UNK EIntr();
extern M2C_UNK D_0072C4C0;

void func_003FC5F8(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = DIntr();
    func_00403118(&D_0072C4C0);
    temp_v0 = func_00403410(arg0);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0x3C) = 0;
    }
    if (temp_s1 != 0) {
        EIntr();
    }
}
