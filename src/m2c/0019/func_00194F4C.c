#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_00194F4C(void *arg0, void *arg1) {
    s32 var_t5;
    void *var_t6;

    var_t5 = 0;
    var_t6 = arg0;
loop_1:
    if (M2C_FIELD(var_t6, void **, 0x8D4) == NULL) {
        goto block_3;
    }
    var_t5 += 1;
    goto block_5;
block_3:
    M2C_FIELD(var_t6, void **, 0x8D4) = arg1;
    M2C_FIELD(arg0, s32 *, 0x8D0) = (s32) (M2C_FIELD(arg0, s32 *, 0x8D0) + 1);
    return 1;
block_5:
    var_t6 += 4;
    if (var_t5 < 0x10) {
        goto loop_1;
    }
    return 0;
}
