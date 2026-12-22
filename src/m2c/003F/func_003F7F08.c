#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004036E0(s32);                         /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */

void func_003F7F08(s32 arg0) {
    s32 temp_s1;

    temp_s1 = DIntr();
    func_004036E0(arg0);
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
}
