#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new(s32);
void monkey_FleeProcess_construct(void *, s32);

void *monkeyProcess_createFlee(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = operator_new(0x20);
    var_s0 = temp_v0;
    monkey_FleeProcess_construct(temp_v0, var_s1);
    return var_s0;
}
