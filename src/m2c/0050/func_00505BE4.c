#include "common.h"
#include "m2c_macros.h"

void func_00505BE4(s32 arg0, s32 arg1, void **arg2) {
    if (arg2 != NULL) {
        M2C_FIELD(*arg2, void (**)(void **), 4)(arg2);
    }
}
