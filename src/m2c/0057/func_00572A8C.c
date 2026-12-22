#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0036C1F8();                            /* extern */
extern M2C_UNK D_006B1558;

void func_00572A8C(void *arg0) {
    u8 scratch[48];
    void *var_s0;

    var_s0 = arg0;
    func_0036C1F8(arg0);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1558;
    M2C_FIELD(var_s0, s32 *, 0x30) = 0;
    M2C_FIELD(var_s0, s32 *, 0x34) = 0;
    M2C_FIELD(var_s0, s32 *, 0x38) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x40) = 0;
    M2C_FIELD(var_s0, s32 *, 0x44) = 0;
    M2C_FIELD(var_s0, s32 *, 0x48) = 0;
    M2C_FIELD(var_s0, s32 *, 0x4C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x50) = 0;
    return;
}
