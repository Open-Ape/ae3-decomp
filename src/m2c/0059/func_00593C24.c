#include "common.h"
#include "m2c_macros.h"

s32 func_00325DB8();                                /* extern */
M2C_UNK func_0032FB64(s32);                         /* extern */

void func_00593C24(void *arg0) {
    if (func_00325DB8(arg0) == 0) {
        return;
    }
    func_0032FB64(M2C_FIELD(arg0, s32 *, 0x168));
}
