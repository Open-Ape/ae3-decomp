#include "common.h"
#include "m2c_macros.h"

s32 func_002366F0();                                /* extern */
M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */

void func_002ABC60(void *arg0) {
    if (func_002366F0() == 0) {
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x40), 8);
    }
}
