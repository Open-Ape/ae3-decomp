#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00260534(s32, s32);                    /* extern */
extern M2C_UNK **D_006496D8;

void func_00266CBC(s32 arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006496D8, s32 *, 0xA4);
    if (temp_t7 != 0) {
        func_00260534(temp_t7 + 4, arg0);
    }
}
