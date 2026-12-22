#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

void func_002D51B0(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    M2C_FIELD(arg2, s32 *, 0x18) = arg3;
    M2C_FIELD(arg2, s32 *, 8) = arg3;
}
