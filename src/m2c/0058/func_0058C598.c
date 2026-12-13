#include "common.h"
#include "m2c_macros.h"

f32 func_00344DC4(void *);
extern void *D_00697154;

s32 func_0058C598(void *arg0) {
    f32 temp_f0;
    f32 temp_f2;

    temp_f0 = func_00344DC4(M2C_FIELD(arg0, void **, 0x20));
    if ((temp_f0 >= 10.0f) && (temp_f0 < 22.0f)) {
        temp_f2 = M2C_FIELD(D_00697154, f32 *, 0xC4);
        M2C_FIELD(D_00697154, f32 *, 0xC4) = (f32) (temp_f2 + ((0.9f - temp_f2) * 0.3f));
    }
    M2C_FIELD(D_00697154, s128 *, 0xB0) = 0;
    M2C_FIELD(D_00697154, f32 *, 0xC0) = 6.0f;
    M2C_FIELD(D_00697154, s128 *, 0xA0) = 0;
    return 0;
}
