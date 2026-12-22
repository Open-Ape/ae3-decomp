#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                      /* extern */

void func_0038A7C4(void **arg0) {
    s32 var_s2;
    void **var_s0;

    var_s2 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x50) > 0) {
        var_s0 = arg0;
        do {
            var_s2 += 1;
            func_0041A3B0(*var_s0);
            var_s0 += 1;
        } while (var_s2 < M2C_FIELD(arg0, s32 *, 0x50));
    }
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
}
