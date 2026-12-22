#include "common.h"
#include "m2c_macros.h"

void *func_0044E280();                           /* extern */
void *malloc(M2C_UNK);                              /* extern */

void func_0044E49C(s32 arg0, s32 *arg1) {
    s32 *var_s0;
    void *var_v0;

    var_s0 = arg1;
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xC);
block_2:
    {
        s32 *q = (s32 *)((u8 *)var_v0 + 8);
        if (q != NULL) {
            *q = *var_s0;
        }
    }
block_4:
    return;
}
