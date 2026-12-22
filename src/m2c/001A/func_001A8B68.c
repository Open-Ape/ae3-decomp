#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A4B0();                        /* extern */

s32 func_001A8B68(void *arg0, void *arg1) {
    void *var_s0;
    void *var_s1;

    var_s0 = arg1;
    M2C_FIELD(arg1, s32 *, 0) = 0x100;
    var_s1 = arg0;
    M2C_FIELD(arg1, s32 *, 4) = 0x100;
    M2C_FIELD(var_s0, s32 *, 8) = func_0028A4B0(func_0028A31C(), M2C_FIELD(M2C_FIELD(var_s1, void **, 4), s32 *, 0x7BC));
    return 1;
}
