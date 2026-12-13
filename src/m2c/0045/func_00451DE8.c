#include "common.h"
#include "m2c_macros.h"

s32 func_0020B470(void *);                             /* extern */

void func_00451DE8(void *arg0) {
    if (func_0020B470(arg0 + 8) != 0) {
        *M2C_FIELD(arg0, s8 **, 0x10) = 0;
    }
}
