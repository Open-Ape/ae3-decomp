#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049ED0C();       /* extern */

void func_001662E0(void *arg0, s32 arg1) {
    s32 *temp_t6;
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 4);
    temp_t6 = M2C_FIELD(temp_t5, s32 **, 4);
    if (temp_t6 != M2C_FIELD(temp_t5, s32 *, 8)) {
        if (temp_t6 != NULL) {
            *temp_t6 = arg1;
        }
        M2C_FIELD(temp_t5, s32 **, 4) = (s32 *) (temp_t6 + 1);
    } else {
        func_0049ED0C(temp_t5, temp_t6, &arg1);
    }
}
