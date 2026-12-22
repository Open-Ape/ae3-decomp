#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017DD80(s32);                         /* extern */

void func_0018360C(void *arg0) {
    s32 temp_a0;
    s32 var_s1;

    func_0017DD80(arg0 + 0x20);
    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x14) > 0) {
        do {
            temp_a0 = M2C_FIELD(arg0, s32 *, 0x1C) + (var_s1 * 0x30);
            var_s1 += 1;
            func_0017DD80(temp_a0);
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 0x14));
    }
}
