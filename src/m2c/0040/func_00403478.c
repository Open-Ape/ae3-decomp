#include "common.h"
#include "m2c_macros.h"

s32 func_00403808(s32);                             /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */

void func_00403478(s32 arg0) {
    s32 temp_s0;

    func_004030E8();
    temp_s0 = DIntr();
    func_00403808(arg0);
    if (temp_s0 != 0) {
        func_0043FBF0();
    }
}
