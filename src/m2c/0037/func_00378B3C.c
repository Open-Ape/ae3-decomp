#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378484(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_00378B3C(void **arg0) {
    void *temp_s0;

    func_003786B0(arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_00378484(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
