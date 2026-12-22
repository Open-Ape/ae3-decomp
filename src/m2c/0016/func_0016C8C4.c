#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0016C8C4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x17C) != 0) {
        M2C_FIELD(arg0, s8 *, 0x178) = 1;
    }
}
