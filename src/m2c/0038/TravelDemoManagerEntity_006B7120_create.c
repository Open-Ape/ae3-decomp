#include "common.h"
#include "m2c_macros.h"

s32 **func_0041B800();

void TravelDemoManagerEntity_006B7120_construct(void *, s32, void *);
M2C_UNK **TravelDemoManagerEntity_006B7120_create(s32 arg0, void *arg1) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s1;
    s32 var_s0;
    void *var_s2;

    temp_v0 = func_0041B800(0x150);
    TravelDemoManagerEntity_006B7120_construct(temp_v0, arg0, arg1);
    return temp_v0;
}
