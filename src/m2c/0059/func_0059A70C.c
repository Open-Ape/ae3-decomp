#include "common.h"
#include "m2c_macros.h"

s32 func_00325DB8();                                /* extern */
M2C_UNK func_003347C8(s32);                         /* extern */

void func_0059A70C(void *arg0) {
    if (func_00325DB8(arg0) == 0) {
        return;
    }
    func_003347C8(M2C_FIELD(arg0, s32 *, 0x20));
}
