#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00373D30();                    /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
M2C_UNK func_005C1CD4();                  /* extern */

s32 func_005C1B68(void *****arg0, s32 *arg1, s32 arg2) {
    void ****var_t6;
    void ***temp_s0;

    var_t6 = *arg0;
    if (var_t6 != *arg1) {
        do {
            temp_s0 = *var_t6;
            if (temp_s0 != NULL) {
                func_00373D30(temp_s0);
                func_0041A3B0(temp_s0);
            }
            func_005C1CD4(arg0);
            var_t6 = *arg0;
        } while (var_t6 != *arg1);
    }
    return arg2;
}
