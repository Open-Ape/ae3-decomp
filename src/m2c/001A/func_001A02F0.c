#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018BFA4(void *, s32);                 /* extern */
s32 func_00275FF8(s32);                             /* extern */

s32 func_001A02F0(void *arg0) {
    func_0018BFA4(arg0 + 0x2fe0, func_00275FF8(M2C_FIELD(arg0, s32 *, 0x20)));
    return 0;
}
