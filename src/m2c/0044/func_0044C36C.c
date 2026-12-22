#include "common.h"

void func_0044C36C(f32 *arg0, void *arg1, f32 fparg0) {
    void **var_t6;
    s32 var_t5;

    var_t6 = (void **)((u8 *)arg0 + 0x128);
    var_t5 = 7;
    arg0 = (f32 *)((u8 *)arg0 + 0x168);
    do {
        if (*var_t6 == arg1) {
            *arg0 = fparg0;
        }
        var_t6 += 2;
        var_t5 -= 1;
        arg0 += 1;
    } while (var_t5 >= 0);
}
