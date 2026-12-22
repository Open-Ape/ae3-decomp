#include "common.h"
#include "m2c_macros.h"

s32 func_003A8360(void *, const char *);                          /* extern */

s32 func_003AADB8(void *arg0, const char *arg1) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8) + 0x30;
    return M2C_FIELD(temp_s0, s32 *, 8) + (func_003A8360(temp_s0, arg1) * 0x10);
}
