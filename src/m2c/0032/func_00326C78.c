#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);
M2C_UNK func_00326CF0(void *);
M2C_UNK func_0033C498(void *);
s32 func_00350970();
M2C_UNK func_00353704(s32);

void func_00326C78(void *arg0) {
    void *temp_a0;

    func_00353704(arg0 + 0x48);
    M2C_FIELD(arg0, s32 *, 0xCC) = (s32) (M2C_FIELD(arg0, s32 *, 0xCC) - 1);
#ifndef VERSION_SCPS_15096
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x47D) != 0) {
        func_00326CF0(arg0);
    }
#endif
    if (func_00350970() != 1) {
        return;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x34);
    if (M2C_FIELD(temp_a0, s32 *, 8) != 0) {
        func_0033C498(temp_a0);
    }
}
