#include "common.h"

void func_005122F0(void *arg0, s32 arg1) {
    void *var_s0;

    var_s0 = arg0;
    if (arg0 != arg1) {
        do {
            func_005121D0(var_s0);
            var_s0 += 0x30;
        } while (var_s0 != arg1);
    }
}
