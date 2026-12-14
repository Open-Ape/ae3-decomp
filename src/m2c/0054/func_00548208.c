#include "common.h"
#include "m2c_macros.h"
extern s32 D_006B0660;

void func_00548208(void *arg0, s32 arg1) {
    s32 var_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0660;
    var_t6 = 5;
    do {
        --var_t6;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s32 *, 0x70) = arg1;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
}
