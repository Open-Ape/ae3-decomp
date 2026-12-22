#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362C1C(s32);                         /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_0036AFF0(void *arg0) {
    if (!(func_0037052C(M2C_FIELD(arg0, s32 *, 0x20)) & 0xFF)) {
        return;
    }
    func_00362C1C(M2C_FIELD(arg0, s32 *, 0x20));
}
