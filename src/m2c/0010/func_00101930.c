#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
s32 DIntr();
M2C_UNK EIntr();
s32 func_00102FB0(void *arg0);

s32 func_00101930(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = DIntr();
    temp_s0 = func_00102FB0(arg0);
    if (temp_s1 != 0) {
        EIntr();
    }
    return temp_s0;
}
