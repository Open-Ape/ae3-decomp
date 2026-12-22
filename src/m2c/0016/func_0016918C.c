#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */

void func_0016918C(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x264);
    if (temp_t7 != 0) {
        func_003B7798(M2C_FIELD(arg0, s32 *, 0x270), temp_t7);
    }
}
