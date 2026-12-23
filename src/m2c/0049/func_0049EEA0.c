#include "common.h"
#include "m2c_macros.h"

typedef f32 (*Handler)(f32);
Handler func_0016507C(u32);

void func_0049EEA0(void *arg0, f32 fparg0) {
    Handler *temp_s0;

    temp_s0 = M2C_FIELD(arg0, Handler **, 0x38);
    *temp_s0 = func_0016507C((s32) fparg0);
}
