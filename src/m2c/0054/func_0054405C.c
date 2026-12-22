#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_002C5E18(s32);                         /* extern */

s32 func_0054405C(void *arg0) {
    func_002C5E18(M2C_FIELD(arg0, s32 *, 8));
    func_00288530(0x21);
    func_00288530(0x1B);
    return 2;
}
