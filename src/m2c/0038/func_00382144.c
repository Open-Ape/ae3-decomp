#include "common.h"
#include "m2c_macros.h"

s128 func_006071C8();

s32 func_00382144(void **arg0) {
    return M2C_FIELD(*arg0, s32 (**)(void **, s128), 8)(arg0, func_006071C8());
}
