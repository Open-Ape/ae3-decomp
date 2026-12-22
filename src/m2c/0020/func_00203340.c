#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E5CC(s32);                         /* extern */
extern M2C_UNK **D_006477E8;

void func_00203340(void) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006477E8, s32 *, 0x48);
    if (temp_t7 >= 0) {
        func_0035E5CC(temp_t7);
    }
}
