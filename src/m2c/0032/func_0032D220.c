#include "common.h"
#include "m2c_macros.h"

extern void *D_00697CF4;

s32 func_0032D220(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s32 *, 0x48) == 6) {
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(M2C_FIELD(D_00697CF4, void **, 0xF0), f32 *, 0x38);
    }
    return 1;
}
