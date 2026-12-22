#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_002B5AB0(void *arg0) {
    if (!(func_0037052C(M2C_FIELD(arg0, s32 *, 0x40)) & 0xFF)) {
        return;
    }
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x40)));
}
