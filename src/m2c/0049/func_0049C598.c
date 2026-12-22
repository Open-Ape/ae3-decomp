#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK func_0049C590;

void func_0049C598(void *arg0) {
    s32 var_t6;
    void *var_a0;

    var_a0 = arg0;
    var_t6 = 3;
    do {
        M2C_FIELD(var_a0, s8 *, 4) = 0;
        M2C_FIELD(var_a0, s8 *, 5) = 0;
        M2C_FIELD(var_a0, M2C_UNK **, 0) = &func_0049C590;
        var_t6 -= 1;
        M2C_FIELD(var_a0, s8 *, 6) = 0;
        var_a0 += 8;
    } while (var_t6 != -1);
}
