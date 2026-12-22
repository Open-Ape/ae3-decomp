#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017C39C(void *, M2C_UNK);             /* extern */

void func_004B20C0(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 4);
    if (M2C_FIELD(temp_t7, u8 *, 0x184) == 0) {
        func_0017C39C(temp_t7 + 0x144, 7);
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x184) = 1;
    }
}
