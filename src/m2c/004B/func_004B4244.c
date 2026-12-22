#include "common.h"
#include "m2c_macros.h"

void func_004B4244(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0xA0);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0xBC)(temp_a0, arg0 + 0xA0);
}
