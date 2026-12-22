#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_001E45D4(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_t7;

    temp_s1 = M2C_FIELD(arg0, void **, 0x18);
    temp_t7 = M2C_FIELD(temp_s1, void **, 0x1D8);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(temp_s1, void **, 0x1D8);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(temp_s1, void **, 0x1D8) = NULL;
    }
}
