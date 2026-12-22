#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_0056E3E8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x59) == 0) {
        M2C_FIELD(arg0, u8 *, 0x59) = 1U;
        return 1;
    }
    return 0;
}
