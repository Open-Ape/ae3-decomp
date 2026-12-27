#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_DanceWaitProcess_construct(void *, s32, s32, s32);

s128 *monkeyProcess_createDanceWait(s32 arg0, s32 arg1, s32 arg2) {
    s128 *temp_v0;
    s128 *var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;

    var_s1 = arg0;
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = operator_new(0x50);
    var_s0 = temp_v0;
    monkey_DanceWaitProcess_construct(temp_v0, var_s1, var_s2, var_s3);
    return var_s0;
}
