#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_FallProcess_construct(void *, s32, s32);

s128 *monkeyProcess_createFall(s32 arg0, s32 arg1) {
    s128 *temp_v0;
    s128 *var_s2;
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = arg1 & 0xFF;
    temp_v0 = operator_new(0x80);
    var_s2 = temp_v0;
    monkey_FallProcess_construct(temp_v0, var_s0, var_s1);
    return var_s2;
}
