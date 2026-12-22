#include "common.h"
#include "m2c_macros.h"

void *func_0015958C();                                /* extern */
void *func_0041B800();                       /* extern */
M2C_UNK func_004D998C();             /* extern */
extern M2C_UNK D_006ADA88;

void *func_00208C38(void) {
    void *temp_s0;

    temp_s0 = func_0041B800(0x20);
    M2C_FIELD(temp_s0, s32 *, 8) = func_0015958C();
    M2C_FIELD(temp_s0, s8 *, 4) = 0;
    M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006ADA88;
    M2C_FIELD(temp_s0, s8 *, 0xC) = 1;
    func_004D998C(temp_s0 + 0x14, 0);
    return temp_s0;
}
