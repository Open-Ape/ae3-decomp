#include "common.h"
#include "m2c_macros.h"

s128 *func_0041B800();

void StrDemoLauncherEntity_construct(s128 *, void *);
s128 *StrDemoLauncherEntity_create(M2C_UNK *arg0) {
    M2C_UNK *var_s1;
    s128 *temp_v0;
    s128 *var_s0;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0xF0);
    var_s0 = temp_v0;
    StrDemoLauncherEntity_construct(temp_v0, var_s1);
    return var_s0;
}
