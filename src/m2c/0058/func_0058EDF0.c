#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0033A950(void *, s32);                 /* extern */

void func_0058EDF0(void *arg0, s32 arg1) {
    s32 temp_a1;
    s32 var_s1;
    s32 var_s2;

    temp_a1 = arg1 & 0xFF;
    var_s1 = 0;
    if (temp_a1 != 0) {
        var_s1 = M2C_FIELD(arg0, u8 *, 0x130) == 0;
    }
    var_s2 = 0;
    if (temp_a1 != 0) {
        var_s2 = M2C_FIELD(arg0, u8 *, 0x130) != 0;
    }
    func_0033A950(M2C_FIELD(arg0, void **, 4), var_s1);
    func_0033A950(arg0 + 0x80, var_s1);
    func_0033A950(arg0 + 0xB4, var_s2);
}
