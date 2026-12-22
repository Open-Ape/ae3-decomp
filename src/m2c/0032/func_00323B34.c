#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B81CC(s32, M2C_UNK);                /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern s32 D_006A331C;

void func_00323B34(void) {
    s32 temp_s0;

    temp_s0 = D_006A331C;
    if (func_00323B0C() != 0) {
        func_002B81CC(temp_s0, 0);
    }
}
