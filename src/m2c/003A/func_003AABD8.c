#include "common.h"
#include "m2c_macros.h"

s32 func_003A8360(void *, const char *);                          /* extern */

s32 func_003AABD8(void *arg0, const char *arg1) {
    return ~func_003A8360(M2C_FIELD(arg0, void **, 8), arg1) != 0;
}
