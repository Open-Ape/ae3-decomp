#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00181AE4(s32);                         /* extern */
M2C_UNK func_00182D50(s32, M2C_UNK);                /* extern */

void func_00197ACC(void *arg0) {
    func_00182D50(M2C_FIELD(arg0, s32 *, 4), 3);
    func_00181AE4(M2C_FIELD(arg0, s32 *, 4) + 0x7C8);
}
