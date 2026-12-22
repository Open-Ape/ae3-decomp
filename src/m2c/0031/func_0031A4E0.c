#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00101120();                            /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern s32 D_00696FC8;

void func_0031A4E0(void) {
    s32 temp_t7;

    temp_t7 = D_00696FC8 - 1;
    D_00696FC8 = temp_t7;
    if (temp_t7 == 0) {
        func_00101120();
    }
}
