#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001B9D8C(void *);                      /* extern */

void func_001B3F7C(void *arg0) {
    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x6E0) > 0) {
        do {
            temp_a0 = arg0 + (var_s0 * 0x60);
            var_s0 += 1;
            func_001B9D8C(temp_a0 + 0xF00);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 0x6E0));
    }
    M2C_FIELD(arg0, s32 *, 0x6E0) = 0;
}
