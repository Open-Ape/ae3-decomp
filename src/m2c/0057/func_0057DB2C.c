#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
s32 func_0057EE14(s32, void *, s32, s32);           /* extern */

void func_0057DB2C(void *arg0, s32 arg1) {
    if (func_0057EE14(arg0 + 8, arg0, arg0 + 0x10, arg1) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
}
