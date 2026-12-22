#include "common.h"
#include "m2c_macros.h"

void func_003593F0(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(arg0, s32 *, 8) += 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
    }
}
