#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027A834(s32, s32);                    /* extern */
M2C_UNK func_0027ED78(void *, s32);                         /* extern */

void func_002801EC(void *arg0, s32 arg1) {
    func_0027ED78(M2C_FIELD(arg0, s32 *, 0x50), arg1);
    func_0027A834(M2C_FIELD(arg0, s32 *, 0x24), arg1);
}
