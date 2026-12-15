#include "common.h"
#include "m2c_macros.h"
extern s32 D_006AD4F8;

void func_004C594C(void *arg0) {
    s32 temp_t7;

    if (M2C_FIELD(arg0, s32 *, 0) != 0x46434644) {
        M2C_FIELD(arg0, s32 *, 0) = 0x46434644;
        temp_t7 = D_006AD4F8 + 1;
        /* matching device: reserve t6 across this operation */
        __asm__ volatile ("" ::: "$14");
        D_006AD4F8 = temp_t7;
        if (temp_t7 == 0) {
            D_006AD4F8 = 1;
        }
        M2C_FIELD(arg0, s32 *, 4) = (s32) D_006AD4F8;
    }
}
