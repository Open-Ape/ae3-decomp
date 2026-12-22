#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_003112C0();                   /* extern */

s32 func_00312390(void *arg0, s32 arg1, s32 arg2) {
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 0;
    var_s3 = arg1 & 0xFF;
    var_s4 = arg2;
    if (M2C_FIELD(arg0, s32 *, 4) <= 0) {
        goto block_8;
    }
loop_2:
    var_s2 = var_s1 * 0x1C;
    var_s1 += 1;
    if (func_003112C0(M2C_FIELD(var_s0, s32 *, 0) + var_s2, var_s3, var_s4) != 0) {
        goto block_4;
    }
    goto block_7;
block_4:
    var_v0 = M2C_FIELD(var_s0, s32 *, 0) + var_s2;
block_6:
    return var_v0;
block_7:
    if (var_s1 < M2C_FIELD(var_s0, s32 *, 4)) {
        goto loop_2;
    }
block_8:
    var_v0 = 0;
    goto block_6;
}
