#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003789A8();                         /* extern */

s32 func_005FCB40(s32 arg0, void *arg1, s32 arg2) {
    func_003789A8(arg0, M2C_FIELD(arg1, s32 *, 0x40), arg2);
    return arg0;
}
