#include "common.h"
#include "m2c_macros.h"

u8 func_001E7470(void *arg0) {
    u8 temp_v0;
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x18);
    temp_v0 = M2C_FIELD(temp_t6, u8 *, 0x22);
    M2C_FIELD(temp_t6, u8 *, 0x22) = 1U;
    return temp_v0;
}
