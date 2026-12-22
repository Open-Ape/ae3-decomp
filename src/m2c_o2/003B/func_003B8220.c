#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003AF9F8(void *, M2C_UNK);             /* extern */

void func_003B8220(void *arg0) {
    s32 temp_s0;
    void *var_t6;

    temp_s0 = arg0 + 0x6868;
    var_t6 = M2C_FIELD(arg0, void **, 0x6884);
    if (var_t6 != temp_s0) {
        do {
            M2C_FIELD(var_t6, s32 *, 0x20) = (s32) (M2C_FIELD(var_t6, s32 *, 0x20) & ~0x1000);
            func_003AF9F8(var_t6, 3);
            var_t6 = M2C_FIELD(arg0, void **, 0x6884);
        } while (var_t6 != temp_s0);
    }
}
