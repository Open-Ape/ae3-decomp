#include "common.h"
#include "m2c_macros.h"

void func_0015DB9C(void *);
extern s32 D_006A3B40;

void func_00452684(void *arg0) {
    s32 *var_a0;
    s32 var_s1;
    s32 var_t6;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 7;
    do {
        var_s1 -= 1;
        func_0015DB9C(var_s0);
        var_s0 += 4;
    } while (var_s1 != -1);
    var_a0 = arg0 + 0x20;
    var_t6 = 7;
    do {
        var_t6 -= 1;
        *var_a0 = D_006A3B40;
        var_a0 += 1;
    } while (var_t6 >= 0);
}
