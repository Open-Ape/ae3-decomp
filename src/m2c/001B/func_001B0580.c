#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_00734C00;

s32 func_001B0580(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x703) = 1;
    M2C_FIELD(arg0, s32 *, 0x5DC) = 0;
    M2C_FIELD(arg0, s8 *, 0x5E0) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x5D4) = &D_00734C00;
    M2C_FIELD(arg0, s8 *, 0x5E2) = 0;
    M2C_FIELD(arg0, s32 *, 0x5EC) = 0;
    func_0018B5E8(arg0 + 0x5F8, 3);
    return 0;
}
