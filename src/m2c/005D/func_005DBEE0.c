#include "common.h"
#include "m2c_macros.h"

void *func_00101584(s32);                            /* extern */
M2C_UNK **func_0044E280();                       /* extern */

s32 *func_005DBEE0(s32 arg0, s32 *arg1) {
    M2C_UNK *var_v0;
    s32 *var_s0;
    s32 *p;

    var_s0 = arg1;
    var_v0 = func_00101584(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xC);
block_2:
    p = (s32 *)((u8 *)var_v0 + 8);
    if (p == NULL) {
        goto block_4;
    }
    *p = *var_s0;
block_4:
    return var_v0;
}
