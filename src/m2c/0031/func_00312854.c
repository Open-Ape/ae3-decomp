#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
extern M2C_UNK D_006B1260;

void *func_00312854(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    var_s0 = arg0;
    var_s1 = arg1;
    temp_v0 = func_0041B800(0x40);
    M2C_FIELD(temp_v0, s32 *, 4) = var_s0;
    M2C_FIELD(temp_v0, s32 *, 8) = var_s1;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B1260;
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
    return temp_v0;
}
