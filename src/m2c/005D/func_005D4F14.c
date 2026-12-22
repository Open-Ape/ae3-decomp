#include "common.h"
#include "m2c_macros.h"

void func_005D4F14(void ***arg0) {
    void **temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
}
