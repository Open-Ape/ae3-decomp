#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();             /* extern */
extern M2C_UNK *D_00698020;

void func_0036436C(void) {
    u8 scratch[16];
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0xC);
    temp_v0[1] = 0;
    D_00698020 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    temp_v0[0] = 0;
    return;
}
