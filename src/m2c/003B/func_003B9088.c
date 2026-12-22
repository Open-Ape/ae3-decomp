#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003B9310();                         /* extern */
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

s32 func_003B9088(s32 arg0, void *arg1) {
    func_003B9310(arg0, M2C_FIELD(arg1, s32 *, 0x10));
    return 0;
}
