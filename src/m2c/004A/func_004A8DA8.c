#include "common.h"
#include "m2c_macros.h"

void func_004A8DA8(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x70);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0xD4)(temp_a0, arg0 + 0x70);
}
