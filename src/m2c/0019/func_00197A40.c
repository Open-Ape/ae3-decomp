#include "common.h"
#include "m2c_macros.h"

void *func_0020B468();                        /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s128 func_00197A40(void *arg0) {
    return M2C_FIELD(func_0020B468(M2C_FIELD(arg0, s32 *, 4) + 0x4C0), s128 *, 0x30);
}
