#include "common.h"
#include "m2c_macros.h"
extern s32 D_006A69E0;

void func_004A18BC(void *arg0, s32 arg1) {
    s32 var_t6;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A69E0;
    var_t6 = 1;
    do {
        --var_t6;
    } while (var_t6 != -1);
}
