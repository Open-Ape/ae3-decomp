#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B800();                            /* extern */
M2C_UNK func_002852C0(M2C_UNK);                     /* extern */
extern s32 D_00635470;
extern s32 D_00649714;

void func_00159AAC(void) {
    if ((D_00635470 == 0) && (D_00649714 & 2)) {
        func_002852C0(0);
    }
    func_0024B800();
}
