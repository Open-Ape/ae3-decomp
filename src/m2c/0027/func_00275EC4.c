#include "common.h"
#include "m2c_macros.h"

s32 func_00275EC4(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), u8 *, 0x32) != 0;
}
