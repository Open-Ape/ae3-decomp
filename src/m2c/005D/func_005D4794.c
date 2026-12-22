#include "common.h"
#include "m2c_macros.h"

void func_005D4794(s32 arg0, void *arg1) {
    s32 var_t7;

    var_t7 = M2C_FIELD(arg1, s32 *, 0x18);
    if (var_t7 > 0) {
        do {
            var_t7 -= 1;
        } while (var_t7 != 0);
    }
}
