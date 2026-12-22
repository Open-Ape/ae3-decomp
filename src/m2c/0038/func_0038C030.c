#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_0038C030(void *arg0) {
    void *temp_s0;

    if (M2C_FIELD(arg0, u8 *, 4) != 0) {
        func_0038D4FC(M2C_FIELD(arg0, void **, 0));
        temp_s0 = M2C_FIELD(arg0, void **, 0);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0U;
    }
}
