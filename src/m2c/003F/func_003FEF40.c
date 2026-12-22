#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
s32 func_00400900(s32);                             /* extern */
void *func_00400920();                              /* extern */

void func_003FEF40(s32 arg0, s32 arg1) {
    void *temp_s2;

    temp_s2 = func_00400920(arg0);
    if ((func_00400900(arg0) != 0) && (arg1 != 0)) {
        M2C_FIELD(temp_s2, s32 *, 0xA4) = arg1;
        M2C_FIELD(temp_s2, s32 *, 0xA8) = arg1;
        M2C_FIELD(temp_s2, s32 *, 0xAC) = (s32) (arg1 + 0x3C);
    }
}
