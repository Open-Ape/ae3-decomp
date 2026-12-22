#include "common.h"
#include "m2c_macros.h"

void func_004CC450(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    func_004CC3C4(temp_a0, (s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 2);
}
