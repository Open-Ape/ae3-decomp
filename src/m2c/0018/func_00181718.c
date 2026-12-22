#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
M2C_UNK func_0015DF6C();                    /* extern */
s32 func_001651E4();                                /* extern */
s32 func_001652A8();                             /* extern */
void *func_0016533C();                           /* extern */
extern void **(***D_0063D564)(M2C_UNK);

void func_00181718(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    if (func_001651E4(arg0) != 0) {
        temp_v0 = func_0016533C(arg0);
        M2C_FIELD(temp_v0, s32 *, 4) = arg2;
        M2C_FIELD(temp_v0, s32 *, 0) = 2;
        M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
        func_0015DF6C(func_001652A8(arg0), arg1);
    }
}
