#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035C4D0(s32, M2C_UNK);                /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
s32 func_003705AC();                                /* extern */
extern s32 D_006971F8;

void func_00334B20(void) {
    if (func_0037052C(D_006971F8) & 0xFF) {
        func_0035C4D0(func_003704E8(D_006971F8), 0);
        D_006971F8 = func_003705AC();
    }
}
