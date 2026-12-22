#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00369078(s32);                         /* extern */
s32 func_00369304(s32);                             /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                     /* extern */
extern s32 D_006981D0;

void func_00368C3C(void **arg0, s32 arg1, s32 arg2) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s32 *, 0x44) = arg2;
    M2C_FIELD(temp_t6, s8 *, 0x3C) = 1;
    M2C_FIELD(temp_t6, s32 *, 0x40) = arg1;
    M2C_FIELD(temp_t6, s8 *, 0x3D) = 0;
    do {
        sceGsSyncV(0);
        func_00369078(D_006981D0);
    } while (func_00369304(D_006981D0) == 0);
}
