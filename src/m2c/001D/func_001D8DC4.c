#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EDE8();                      /* extern */

s32 func_001D8DC4(void *arg0) {
    void *temp_t7;
    void *temp_t7_2;
    void *var_s0;

    var_s0 = arg0;
    temp_t7 = M2C_FIELD(arg0, void **, 0);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    func_0036EDE8(temp_t7);
block_2:
    temp_t7_2 = M2C_FIELD(var_s0, void **, 4);
    if (temp_t7_2 == NULL) {
        goto block_4;
    }
    func_0036EDE8(temp_t7_2);
block_4:
    M2C_FIELD(var_s0, void **, 4) = NULL;
    M2C_FIELD(var_s0, void **, 0) = NULL;
    return 1;
}
