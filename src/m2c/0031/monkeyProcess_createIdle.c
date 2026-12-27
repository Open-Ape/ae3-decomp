#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new(s32);
void monkey_IdleProcess_construct(void *, s32);

void *monkeyProcess_createIdle(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = operator_new(0x90);
    var_s0 = temp_v0;
    monkey_IdleProcess_construct(temp_v0, var_s1);
    return var_s0;
}
