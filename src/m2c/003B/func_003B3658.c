#include "common.h"
#include "m2c_macros.h"

s32 func_003B7DF0();                      /* static */

s32 func_003B3658(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x24) = arg1;
    M2C_FIELD(arg0, s32 *, 0x28) = arg2;
    func_003B7DF0(arg0);
    return 0;
}
