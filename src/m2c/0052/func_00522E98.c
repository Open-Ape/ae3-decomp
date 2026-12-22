#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001032FC();                         /* extern */

void func_00522E98(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 8) < 6) {
        M2C_FIELD(arg0, s32 *, 8)++;
        func_001032FC(M2C_FIELD(arg0, s32 *, 8));
    }
}
