#include "common.h"
#include "m2c_macros.h"

s32 func_00393198(s32 arg0, s32 *arg1) {
    if (arg1 != NULL) {
        return (u32) (*arg1 - 1) < 4U;
    }
    return 0;
}
