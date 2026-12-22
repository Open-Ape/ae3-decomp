#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275EB8(void *, M2C_UNK);             /* extern */

s32 func_00171E4C(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x34);
    M2C_FIELD(temp_t7, s8 *, 0xA1) = 0;
    M2C_FIELD(temp_t7, s8 *, 0x176) = 0;
    func_00275EB8(temp_t7, 0);
    return 0;
}
