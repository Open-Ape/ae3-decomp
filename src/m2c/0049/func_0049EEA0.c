#include "common.h"
#include "m2c_macros.h"

s32 func_0016507C(s32, void *);

void func_0049EEA0(void *arg0, void *arg1, f32 fparg0) {
    s32 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 **, 0x38);
    *temp_s0 = func_0016507C((s32) fparg0, arg1);
}
