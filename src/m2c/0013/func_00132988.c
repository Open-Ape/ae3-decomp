#include "common.h"
#include "m2c_macros.h"

void func_00132988(void *arg0, s32 arg1) {
    M2C_UNK (*temp_t7)();
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK (**)(), 0);
    if (temp_t7 != NULL) {
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        temp_t7();
        if (arg1 == 4) {
            temp_t7_2 = M2C_FIELD(arg0, s32 *, 0xC);
            if (temp_t7_2 != 0) {
                func_00132958(arg0, temp_t7_2);
            }
        }
    }
}
