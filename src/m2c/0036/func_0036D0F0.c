#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_005B9E6C(s32);                         /* extern */

void func_0036D0F0(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_005B9E6C(temp_s0 + 0x200);
        func_0041A3B0(temp_s0);
    }
}
