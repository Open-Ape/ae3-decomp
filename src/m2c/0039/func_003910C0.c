#include "common.h"
#include "m2c_macros.h"

s32 func_00370660(f32);                             /* extern */
M2C_UNK func_0038FED8(s32, M2C_UNK);                /* extern */
extern s32 D_00699D60;

void func_003910C0(void) {
    D_00699D60 = 0;
    func_0038FED8(func_00370660(1.9999999f), 0);
}
