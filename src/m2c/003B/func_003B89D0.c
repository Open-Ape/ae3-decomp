#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

s32 func_003B89D0(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s32 *, 0x24) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s32 *, 4) = M2C_FIELD(arg1, s32 *, 4);
        M2C_FIELD(arg0, void **, 0xC) = M2C_FIELD(arg1, void **, 0xC);
        M2C_FIELD(arg1, void **, 4) = NULL;
        M2C_FIELD(arg0, s32 *, 0x24) += M2C_FIELD(arg1, s32 *, 0x24);
        M2C_FIELD(arg1, void **, 0xC) = arg1;
        M2C_FIELD(arg1, s32 *, 0x24) = 0;
    }
    return 0;
}
