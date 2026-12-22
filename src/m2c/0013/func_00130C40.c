#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362C1C(s32);                         /* extern */
M2C_UNK func_00362D14(s32, M2C_UNK);                /* extern */
M2C_UNK func_00363028(s32);                         /* extern */
s32 func_0037052C(s32);                             /* extern */
extern s32 D_006326A8;

void func_00130C40(void) {
    if (func_0037052C(D_006326A8) & 0xFF) {
        func_00362D14(D_006326A8, 0);
        func_00362C1C(D_006326A8);
        func_00363028(D_006326A8);
    }
}
