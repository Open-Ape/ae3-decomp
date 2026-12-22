#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
extern M2C_UNK D_006B0B60;

void *func_0030C4CC(void *arg0, void *arg1) {
    s128 *temp_v0;
    s32 var_s0;
    s32 var_s1;

    var_s0 = (s32)arg0;
    var_s1 = (s32)arg1;
    temp_v0 = func_0041B800(0x18);
    M2C_FIELD(temp_v0, s32 *, 4) = var_s0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = var_s1;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B0B60;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    return temp_v0;
}
