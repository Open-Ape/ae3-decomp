#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800(s32);
void func_00574C0C(void *, s32);

void *func_003162A0(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x90);
    var_s0 = temp_v0;
    func_00574C0C(temp_v0, var_s1);
    return var_s0;
}
