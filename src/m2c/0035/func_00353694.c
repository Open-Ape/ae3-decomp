#include "common.h"
#include "m2c_macros.h"
void func_00352944();

void func_00353694(void **arg0) {
    s32 temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = var_s0 * 4;
            var_s0 += 1;
            func_00352944(*(s32 *)(temp_t7 + M2C_FIELD(arg0, s32 *, 4)));
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void **), 0x10)(arg0);
}
