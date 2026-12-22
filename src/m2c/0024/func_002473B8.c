#include "common.h"

extern s128 *(*D_006AF100)(void *, s128 *);
extern s128 *(*D_006AF178)(void *, s128 *);

void func_002473B8(s128 *arg0, s128 arg1, s32 arg2) {
    s128 *var_a0;
    s32 var_a2;

    var_a0 = arg0;
    var_a2 = arg2;
    if (var_a2 > 0) {
        do {
            *var_a0 = arg1;
            var_a2 -= 1;
            var_a0 += 1;
        } while (var_a2 != 0);
    }
}
