#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s128 func_004C1B3C(s32, s128, s128, s128 *);      /* extern */

s128 func_00186448(void *arg0, s128 arg1) {
    s128 sp0;
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x140);
    if (temp_t7 != 0) {
        return func_004C1B3C(temp_t7, M2C_FIELD(arg0, s128 *, 0), arg1, &sp0);
    }
    return arg1;
}
