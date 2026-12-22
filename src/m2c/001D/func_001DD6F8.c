#include "common.h"
#include "m2c_macros.h"

s8 *func_001DD6F8(s8 *arg0) {
    s8 *var_t5;
    s8 *var_t6;
    s8 var_t7;

    var_t7 = *arg0;
    var_t5 = NULL;
    var_t6 = arg0;
loop_1:
    if (var_t7 != 0) {
        var_t5 = ((*var_t6 ^ 0x2F) == 0) ? var_t6 : var_t5;
        var_t6 += 1;
        var_t7 = *var_t6;
        goto loop_1;
    }
    return (var_t5 != NULL) ? (var_t5 + 1) : arg0;
}
