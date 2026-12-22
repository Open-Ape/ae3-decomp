#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275C90(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_001BA044(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, void **, 0);
    if (temp_s0 != NULL) {
        func_00275C90(temp_s0);
        func_0041A3B0(temp_s0);
        temp_s0_2 = M2C_FIELD(arg0, void **, 4);
        M2C_FIELD(arg0, void **, 0) = NULL;
        if (temp_s0_2 != NULL) {
            func_00275C90(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
        M2C_FIELD(arg0, void **, 4) = NULL;
    }
}
