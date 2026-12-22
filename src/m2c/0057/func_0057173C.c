#include "common.h"
#include "m2c_macros.h"

s32 func_003126E8(s32);                             /* extern */

void func_0057173C(void *arg0) {
    void **temp_t7;
    void *temp_s0;

    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void ***, 0x64);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    temp_s0 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_s0, s32 *, 0x64) = func_003126E8(M2C_FIELD(temp_s0, s32 *, 0x60));
}
