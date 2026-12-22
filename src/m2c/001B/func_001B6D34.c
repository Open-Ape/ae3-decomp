#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0018B5E8();                /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */

s32 func_001B6D34(void *arg0, s32 arg1) {
    s32 (***temp_a0)(M2C_UNK);

    temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 (****)(M2C_UNK), 0x688);
    if ((**temp_a0)(temp_a0) != 0x1C) {
        func_0018B5E8(arg1, 1);
    }
    return 0;
}
