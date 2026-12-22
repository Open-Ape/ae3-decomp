#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

s32 func_003B92E0(s32 arg0, void *arg1) {
    return M2C_FIELD(arg1, s32 (**)(s32, s32), 0x10)(M2C_FIELD(arg1, s32 *, 0x14), M2C_FIELD(arg1, s32 *, 0x18)) != 0;
}
