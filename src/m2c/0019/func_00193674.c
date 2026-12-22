#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018BD84(s32, M2C_UNK);                /* extern */
M2C_UNK func_0020CCB0(void *);                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_00193674(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x1C);
    if (temp_s0 != NULL) {
        func_0020CCB0(temp_s0);
        if (M2C_FIELD(temp_s0, s32 *, 0x4C) == 4) {
            func_0018BD84(arg1, 9);
        }
    }
    return 0;
}
