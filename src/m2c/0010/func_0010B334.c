#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E474(s32);                         /* extern */
M2C_UNK func_0035E638(s32, M2C_UNK);                /* extern */

void func_0010B334(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 >= 0) {
        func_0035E638(temp_t7, 1);
        func_0035E474(M2C_FIELD(arg0, s32 *, 0));
        M2C_FIELD(arg0, s32 *, 0) = -1;
    }
}
