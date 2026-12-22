#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                      /* extern */
M2C_UNK func_00103F8C();                 /* extern */
M2C_UNK func_00275BC4();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
struct Entry *func_0047EB04(s32);                      /* static */

void func_0047CDF0(void *arg0) {
    M2C_UNK **var_s0;
    void *var_s1;

    var_s1 = arg0;
    func_00103DD8(arg0);
    func_00103F8C(var_s1, M2C_FIELD(var_s1, s32 *, 0x178));
    func_00103F8C(var_s1, M2C_FIELD(var_s1, s32 *, 0x124));
    var_s0 = M2C_FIELD(var_s1, M2C_UNK ***, 0x128);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00275BC4(var_s0);
    func_0041A3B0(var_s0);
block_2:
    M2C_FIELD(var_s1, M2C_UNK ***, 0x128) = NULL;
    M2C_FIELD(var_s1, s32 *, 0x178) = 0;
    return;
}
