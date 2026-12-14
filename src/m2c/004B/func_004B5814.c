#include "common.h"
#include "m2c_macros.h"
extern s32 D_006AB5B0;

void func_004B5814(void *arg0, s32 arg1) {
    s32 var_t6;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s32 *, 0xC) = -1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AB5B0;
    var_t6 = 1;
    do {
        --var_t6;
    } while (var_t6 != -1);
}
