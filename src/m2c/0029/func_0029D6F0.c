#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_002ABCA0(s32, f32, f32);               /* extern */
M2C_UNK func_002B8354(s32, f32, f32);               /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_0038BE74(M2C_UNK *);                   /* extern */
extern M2C_UNK D_00692560;
extern s32 D_00692590;
extern s32 D_00692598;
extern s32 D_006925A0;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern s8 D_0073FE44;

void func_0029D6F0(void) {
    if (func_0037052C(D_00692590) & 0xFF) {
        func_001F0268(func_003704E8(D_00692590));
    }
    if (func_0037052C(D_00692598) & 0xFF) {
        func_001F0268(func_003704E8(D_00692598));
    }
    if (func_0037052C(D_006925A0) & 0xFF) {
        func_001F0268(func_003704E8(D_006925A0));
    }
    func_002B8354(D_006A331C, 1.0f, 0.16f);
    func_002ABCA0(D_006A3318, 1.0f, 0.16f);
    func_0038BE74(&D_00692560);
    D_0073FE44 = 0;
}
