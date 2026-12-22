#include "common.h"
#include "m2c_macros.h"

void *func_0044E280();                            /* extern */
void *malloc(u32);                                   /* extern */

void func_004CF610(s32 *arg0) {
    u32 *var_v0;

    var_v0 = malloc(0xCU);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xCU);
block_2:
    *arg0 = (s32) var_v0;
    M2C_FIELD(var_v0, u32 **, 0) = var_v0;
    M2C_FIELD(var_v0, u32 **, 4) = var_v0;
}
