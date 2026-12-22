#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_006A5EB8;

void func_0042B21C(s32, s32, s32);
void func_0016612C(void *arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s1;
    s32 pad[4];
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A5EB8;
    temp_v0 = func_0041B800(0xC);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    var_s1 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    func_0042B21C(0, 0, 0);
    M2C_FIELD(var_s0, M2C_UNK ***, 4) = var_s1;
    return;
}
