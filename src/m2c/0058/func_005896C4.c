#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

void func_005896C4(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0x40);
}
