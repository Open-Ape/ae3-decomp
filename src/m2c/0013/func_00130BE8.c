#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362C94(s32);                         /* extern */
s32 func_0037052C(s32);                             /* extern */
extern s32 D_006326A8;

void func_00130BE8(void *arg0) {
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x14);
    if ((temp_t6 != 0) && (temp_t6 != 0x15) && (func_0037052C(D_006326A8) & 0xFF)) {
        func_00362C94(D_006326A8);
    }
}
