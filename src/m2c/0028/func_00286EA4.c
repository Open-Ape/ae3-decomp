#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00287480();                            /* extern */
extern f32 D_0064AEE0;
extern u8 D_0064AEE4;

void func_00286EA4(s32 arg0) {
    D_0064AEE0 = 400.0f;
    D_0064AEE4 = arg0;
    func_00287480();
}
