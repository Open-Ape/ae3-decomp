#include "common.h"
#include "m2c_macros.h"
void func_001656F4();
void func_0034AE04();

void func_0034C0A8(void *arg0) {
    s32 temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = var_s0 * 4;
            var_s0 += 1;
            func_0034AE04(*(s32 *)(temp_t7 + M2C_FIELD(arg0, s32 *, 4)));
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
    func_001656F4(0);
}
