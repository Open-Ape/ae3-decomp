#include "common.h"

s32 func_00362178(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
extern s32 D_006971F8;

void func_00334AD4(s32 arg0) {
    if (!(func_0037052C(D_006971F8) & 0xFF)) {
        D_006971F8 = func_00362178(arg0);
    }
}
