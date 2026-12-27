#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
void monkey_FlameProcess_construct(void *, s32, s32);

void *monkeyProcess_createFlame(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s2;
    void *temp_v0;
    void *var_s1;

    var_s0 = arg0;
    var_s2 = arg1;
    temp_v0 = operator_new(0xB0);
    var_s1 = temp_v0;
    monkey_FlameProcess_construct(temp_v0, var_s0, var_s2);
    return var_s1;
}
