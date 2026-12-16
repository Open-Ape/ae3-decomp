#include "common.h"
#include "m2c_macros.h"
void **func_00352868(void *);
void func_00352BFC(void *, s32);

void func_00356B2C(void **arg0) {
    s32 var_s0;
    void **var_s1;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        var_s1 = arg0;
        do {
            void *entry = M2C_FIELD(var_s1, void ***, 4)[var_s0];
            if (func_00352868(entry) == 0) {
                func_00352BFC(var_s1, var_s0);
            } else {
                var_s0 += 1;
            }
        } while (var_s0 < M2C_FIELD(var_s1, s32 *, 8));
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void **), 0x1C)(arg0);
}
