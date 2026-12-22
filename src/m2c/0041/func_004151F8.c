#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00414F90();                            /* extern */
extern s32 D_0069E614;

void func_004151F8(void) {
    s32 temp_t7;

    temp_t7 = D_0069E614 - 1;
    D_0069E614 = temp_t7;
    if (temp_t7 == 0) {
        func_00414F90();
    }
}
