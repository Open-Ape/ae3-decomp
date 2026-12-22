#include "common.h"
#include "m2c_macros.h"

void func_001DDB30(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    M2C_FIELD(*temp_t7, void (**)(void **, s32), 4)(temp_t7, M2C_FIELD(arg0, s32 *, 0));
}
