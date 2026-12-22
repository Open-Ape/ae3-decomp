#include "common.h"
#include "m2c_macros.h"

void func_0025B844(void *arg0) {
    void **temp_t7_2;
    void *temp_t7;
    void *var_s0;

    temp_t7 = M2C_FIELD(arg0, void **, 8);
    var_s0 = temp_t7;
    if (temp_t7 != NULL) {
        do {
            temp_t7_2 = M2C_FIELD(var_s0, void ***, 0xC);
            var_s0 = M2C_FIELD(var_s0, void **, 4);
            if (temp_t7_2 != NULL) {
                M2C_FIELD(*temp_t7_2, void (**)(void **), 4)(temp_t7_2);
            }
        } while (var_s0 != NULL);
    }
}
