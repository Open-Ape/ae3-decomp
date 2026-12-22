#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003790A8();                            /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_005E4FF8(void *);                      /* extern */
M2C_UNK func_005E5058(s32);                         /* extern */

void func_00378D08(void **arg0) {
    void *temp_s0;

    func_003790A8(arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_005E5058(temp_s0 + 4);
        func_005E4FF8(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
