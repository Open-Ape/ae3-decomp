#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
void monkey_OutlawProcess_construct(void *, s32, s32, s32);

void *monkeyProcess_createOutlaw(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = operator_new(0x90);
    var_s0 = temp_v0;
    monkey_OutlawProcess_construct(temp_v0, var_s1, var_s2, var_s3);
    return var_s0;
}
