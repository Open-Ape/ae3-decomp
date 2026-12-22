#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362D14(s32, M2C_UNK);                /* extern */
s32 func_0037052C(s32);                             /* extern */
extern s32 D_006326A8;

void func_00130C98(void) {
    if (func_0037052C(D_006326A8) & 0xFF) {
        func_00362D14(D_006326A8, 0);
    }
}
