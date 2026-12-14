#include "common.h"
#include "m2c_macros.h"
extern s32 D_006A4858;

void func_0046A338(void *arg0) {
    s32 var_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A4858;
    var_t6 = 3;
    do {
        --var_t6;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
}
