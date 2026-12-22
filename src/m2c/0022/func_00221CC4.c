#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK D_006AE410;

void *func_00221CC4(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0xC);
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AE410;
    return temp_v0;
}
