#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00105710(s32, s32);                         /* extern */

s32 func_0010F56C(s32 arg0, void *arg1, const void *unused) {
    func_00105710(arg0, M2C_FIELD(arg1, s32 *, 0x1C));
    return arg0;
}
