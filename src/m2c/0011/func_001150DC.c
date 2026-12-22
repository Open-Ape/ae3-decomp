#include "common.h"
#include "m2c_macros.h"

void *(***func_0015DCDC(s32, s32))(M2C_UNK);        /* extern */
M2C_UNK func_00428C70();                    /* extern */
void func_00115114();             /* static */
extern void *D_006A59F8;

void func_001150DC(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_00115114(var_s0, 0);
    func_00428C70(M2C_FIELD(var_s0, s32 *, 0x48), M2C_FIELD(D_006A59F8, s32 *, 0xC));
    return;
}
