#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
extern s32 D_006318A8;

void func_00116194(s32 *arg0) {
    if (func_0037052C(D_006318A8) & 0xFF) {
        func_001F0268(func_003704E8(D_006318A8));
    }
    func_0036EDE8(*arg0);
}
