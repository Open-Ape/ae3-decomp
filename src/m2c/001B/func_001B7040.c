#include "common.h"
#include "m2c_macros.h"

s32 func_001B7040(void *arg0) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x5A4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x38)(temp_a0, arg0 + 0x5A4);
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x610);
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x38)(temp_a0_2, arg0 + 0x610);
    return 0;
}
