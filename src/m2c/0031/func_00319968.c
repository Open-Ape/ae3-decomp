#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00101298();                            /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
void *func_0028A31C(void);
void func_0028A7E8(void *, s32, s32);
M2C_UNK func_0031A4E0();                            /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
void func_00319B50();                     /* static */

s32 func_00319968(void *arg0) {
    s32 var_v0;
    void *var_s0;

    var_v0 = 0;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        goto block_6;
    }
    if (M2C_FIELD(arg0, s32 *, 8) < 0) {
        goto block_5;
    }
    func_00101298();
loop_3:
    if (M2C_FIELD(var_s0, s32 *, 8) < 0) {
        goto block_5;
    }
    func_00319B50(var_s0);
    goto loop_3;
block_5:
    func_0028A7E8(func_0028A31C(), M2C_FIELD(var_s0, s32 *, 4), 0);
    M2C_FIELD(var_s0, s32 *, 4) = -1;
    func_0036EDE8(M2C_FIELD(var_s0, s32 *, 0));
    M2C_FIELD(var_s0, s32 *, 0) = 0;
    func_0031A4E0();
    var_v0 = 1;
block_6:
    return var_v0;
}
