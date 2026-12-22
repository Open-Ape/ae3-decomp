#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003AED58(s32, s32, s32);               /* extern */

void func_0028A7C4(void **arg0, s32 arg1) {
    void *temp_t7;

    temp_t7 = *arg0;
    func_003AED58(arg1, M2C_FIELD(temp_t7, s32 *, 0), M2C_FIELD(temp_t7, s32 *, 4));
}
