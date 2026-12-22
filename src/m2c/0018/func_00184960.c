#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

void func_00184960(s32 arg0, s128 arg1) {
    s128 *var_a0;
    s32 var_t7;

    var_a0 = arg0 + 0x10;
    var_t7 = 2;
    do {
        *var_a0 = arg1;
        var_t7 -= 1;
        var_a0 += 2;
    } while (var_t7 >= 0);
}
