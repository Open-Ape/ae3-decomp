#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003B7798();                    /* extern */
extern void *D_00649434;
extern s32 D_00699A04;

void func_00384858(void) {
    s32 a = M2C_FIELD(D_00649434, s32 *, 0x28);
    s32 b = D_00699A04;
    if (b != 0) {
        func_003B7798(a, b);
    }
}
