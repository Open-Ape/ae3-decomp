#include "common.h"
#include "m2c_macros.h"

s32 func_004A2CC4(void **arg0, s32 arg1, void **arg2, s8 *arg3) {
    *arg3 = 0;
    M2C_FIELD(*arg2, void (**)(void **, s32, M2C_UNK), 0xC4)(arg2, M2C_FIELD(*arg0, s32 (**)(void **), 8)(arg0), 0x11);
    return 0;
}
