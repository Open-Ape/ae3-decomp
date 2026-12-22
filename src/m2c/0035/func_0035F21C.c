#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EDFBC(void *, s32);                 /* extern */
s32 func_0035E4E4(s32, M2C_UNK);                    /* extern */

void func_0035F21C(void *arg0) {
    s32 var_a1;

    var_a1 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        var_a1 = func_0035E4E4(M2C_FIELD(arg0, s32 *, 0x30), 0) != 0;
    }
    func_001EDFBC(arg0, var_a1);
}
