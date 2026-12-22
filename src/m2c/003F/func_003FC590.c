#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00403118(M2C_UNK *);                   /* extern */
s32 *func_00403410(s32);                            /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
extern M2C_UNK D_0072C4C0;

void func_003FC590(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = DIntr();
    func_00403118(&D_0072C4C0);
    temp_v0 = func_00403410(arg0);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0x40) = 1;
    }
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
}
