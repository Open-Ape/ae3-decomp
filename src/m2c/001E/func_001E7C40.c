#include "common.h"
#include "m2c_macros.h"

void *func_001E7B80();          /* extern */

u32 func_001E7C40(void *arg0, const char *arg1) {
    return M2C_FIELD(func_001E7B80(arg0, arg1), u32 *, 0x20);
}
