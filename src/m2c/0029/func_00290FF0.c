#include "common.h"
#include "m2c_macros.h"

void *func_00290F68();                              /* extern */

s32 func_00290FF0(s32 arg0) {
    return M2C_FIELD(M2C_FIELD(func_00290F68(arg0), void **, 0x68), s32 *, 0x20);
}
