#include "common.h"
#include "m2c_macros.h"

void func_0055C8B8(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x28);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xc)(temp_t7);
    }
}
