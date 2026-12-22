#include "common.h"
#include "m2c_macros.h"

void **func_0025B66C(void *);                       /* extern */

void func_0025B894(void *arg0, s32 arg1, s32 arg2) {
    void **var_v0;

    var_v0 = func_0025B708(arg0, arg1, arg2);
loop_1:
    if (var_v0 != NULL) {
        M2C_FIELD(*var_v0, void (**)(void **), 4)(var_v0);
        var_v0 = func_0025B66C(arg0);
        goto loop_1;
    }
}
