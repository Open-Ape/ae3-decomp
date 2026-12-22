#include "common.h"
#include "m2c_macros.h"

void func_001793B4(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x70);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0x138)(temp_t7);
    }
}
