#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(M2C_UNK);
s32 func_0044E280(M2C_UNK);

void func_00524504(s32 *arg0) {
    s32 var_v0;

    *arg0 = 0;
    var_v0 = func_00101584(0x30);
    if (var_v0 == 0) {
        var_v0 = func_0044E280(0x30);
    }
    *arg0 = var_v0;
}
