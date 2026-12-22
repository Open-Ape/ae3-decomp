#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_00319834();                      /* extern */

void func_001ACA48(void *arg0) {
    s32 var_s2;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s1 = arg0;
    var_s2 = 1;
loop_1:
    var_s2 -= 1;
    func_00319834(var_s0);
    var_s0 += 0x18;
    if (var_s2 != -1) {
        goto loop_1;
    }
    M2C_FIELD(var_s1, s32 *, 0x30) = 0;
    M2C_FIELD(var_s1, s32 *, 0x44) = 0;
    return;
}
