#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017C39C(void *, M2C_UNK);             /* extern */

void func_004B1F54(void *arg0, s32 arg1) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_a0, s32 *, 0x180) = arg1;
    func_0017C39C(temp_a0 + 0x144, 3);
}
