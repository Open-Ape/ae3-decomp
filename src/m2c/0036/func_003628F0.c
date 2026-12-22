#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EDE8(s32);                         /* extern */
extern s32 D_00697F14;
extern s32 D_00697F18;

void func_003628F0(void) {
    if (D_00697F14 != 0) {
        func_0036EDE8(D_00697F14);
        D_00697F14 = 0;
    }
    if (D_00697F18 != 0) {
        func_0036EDE8(D_00697F18);
        D_00697F18 = 0;
    }
}
