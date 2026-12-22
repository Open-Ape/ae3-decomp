#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D5A8();                      /* extern */
M2C_UNK func_0036F178();                         /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_005B9F78();                         /* extern */

void func_003712D0(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_0036F178(temp_s0 + 0x18);
        func_0036F178(temp_s0 + 8);
        func_005B9F78(temp_s0 + 4);
        func_0036D5A8(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
