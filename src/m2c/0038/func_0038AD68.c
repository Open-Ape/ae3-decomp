#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0038AD68(s8 *arg0) {
    s32 var_t5;
    s32 var_t7;
    s8 *var_a0;
    s8 *var_t6;

    var_a0 = arg0;
    var_t5 = 0x7F;
    var_t6 = var_a0;
    do {
        M2C_FIELD(var_t6, s32 *, 0xC) = 0;
        var_t5 -= 1;
        var_t6 += 0x20;
    } while (var_t5 != -1);
    var_t7 = 0x7F;
    do {
        *var_a0 = 0;
        var_t7 -= 1;
        var_a0 += 0x20;
    } while (var_t7 >= 0);
}
