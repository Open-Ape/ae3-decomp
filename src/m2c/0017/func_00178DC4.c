#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017DA08(void *, M2C_UNK);             /* extern */

s32 func_00178DC4(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 8);
    M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x14), s8 *, 0xAC) = 0;
    func_0017DA08(temp_a0 + 0x610, 0);
    return 0;
}
