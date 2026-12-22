#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00414D20();                          /* extern */
extern s32 D_0069E614;
extern u8 D_0069E618;

void func_00415170(void) {
    s32 v = D_0069E614;
    if (v == 0) {
        D_0069E618 = 1;
        func_00414D20(1);
        v = D_0069E614;
    }
    D_0069E614 = v + 1;
}
