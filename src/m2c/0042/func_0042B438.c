#include "common.h"
#include "m2c_macros.h"

s32 QueryIntrContext();
M2C_UNK EIntr();
extern s32 D_006A1768;
extern s32 D_006A176C;

void __malloc_unlock(void) {
    s32 temp_t7;

    if ((QueryIntrContext() != 1) && (temp_t7 = D_006A1768 - 1, D_006A1768 = temp_t7, (temp_t7 == 0))) {
        if (D_006A176C != 0) {
            D_006A176C = 0;
            EIntr();
        }
    }
}
