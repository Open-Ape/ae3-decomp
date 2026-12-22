#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                   /* extern */

typedef struct { u8 pad[0xC]; M2C_UNK *a[16]; M2C_UNK *b[1]; } S25C4;
s32 func_002525C4(s32 arg0, s32 arg1) {
    M2C_UNK *var_s0;
    s32 var_v0;
    M2C_UNK **var_s1;

    var_v0 = 0;
    arg0 += 0xC; var_s1 = (M2C_UNK **)(arg1 * 4 + arg0);
    if (arg1 >= 0) {
        var_s0 = var_s1[16];
        func_0024F6AC(var_s0);
        if (var_s0 != NULL) {
            func_0041A3B0(var_s0);
        }
        var_s1[16] = NULL;
        var_v0 = 1;
    }
    return var_v0;
}
