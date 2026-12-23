#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

void *(***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK func_00428C70();
void func_00115114();

void func_001150DC(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_00115114(var_s0, 0);
    func_00428C70(M2C_FIELD(var_s0, s32 *, 0x48), D_006A59F8->frames);
    return;
}
