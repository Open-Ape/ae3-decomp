#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_CalmProcess_construct(void *, s32, s32);

/* Creates the process of a calm monkey; the pointer tells where its path is kept. */
s128 *monkeyProcess_createCalm(s32 arg0, s32 arg1) {
    s128 *temp_v0;
    s128 *var_s1;
    s32 var_s0;
    s32 var_s2;

    var_s0 = arg0;
    var_s2 = arg1;
    temp_v0 = operator_new(0x20);
    var_s1 = temp_v0;
    monkey_CalmProcess_construct(temp_v0, var_s0, var_s2);
    return var_s1;
}
