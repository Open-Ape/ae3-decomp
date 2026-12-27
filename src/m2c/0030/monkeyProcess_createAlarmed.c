#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 *operator_new();
void monkey_AlarmedProcess_construct(void *, s32, s32, s32);

/* Creates the process of an alarmed monkey; the pointer tells where its escape path is kept, the flag skips the moment
 * of surprise. */
s128 *monkeyProcess_createAlarmed(s32 arg0, s32 arg1, s32 arg2) {
    s128 *temp_v0;
    s128 *var_s1;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;

    var_s3 = arg0;
    var_s0 = arg2 & 0xFF;
    var_s2 = arg1;
    temp_v0 = operator_new(0x24);
    var_s1 = temp_v0;
    monkey_AlarmedProcess_construct(temp_v0, var_s3, var_s2, var_s0);
    return var_s1;
}
