#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A3304(void *arg0) {
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t5, s8 *, 0x851) = 1;
    M2C_FIELD(temp_t5, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x48C) | 0x20);
}
