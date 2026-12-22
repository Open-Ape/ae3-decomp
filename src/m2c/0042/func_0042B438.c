#include "common.h"
#include "m2c_macros.h"

s32 func_004365B0();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
extern s32 D_006A1768;
extern s32 D_006A176C;

void __malloc_unlock(void) {
    s32 temp_t7;

    if ((func_004365B0() != 1) && (temp_t7 = D_006A1768 - 1, D_006A1768 = temp_t7, (temp_t7 == 0))) {
        if (D_006A176C != 0) {
            D_006A176C = 0;
            func_0043FBF0();
        }
    }
}
