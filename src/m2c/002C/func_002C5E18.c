#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void **);                     /* extern */

void func_002C5E18(void **arg0) {
    M2C_UNK (*temp_t7)(void *);
    void *temp_s0;
    void *var_a0;

    var_a0 = *arg0;
    if (var_a0 != NULL) {
        do {
            temp_t7 = M2C_FIELD(var_a0, M2C_UNK (**)(void *), 4);
            temp_s0 = M2C_FIELD(var_a0, void **, 0xC);
            if (temp_t7 != NULL) {
                temp_t7(var_a0);
            }
            *arg0 = temp_s0;
            var_a0 = temp_s0;
        } while (temp_s0 != NULL);
        func_0041A3B0(arg0);
    }
}
