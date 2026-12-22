#include "common.h"
#include "m2c_macros.h"

s32 func_00195AA0(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x4EC);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x4EC);
    return 0;
}
