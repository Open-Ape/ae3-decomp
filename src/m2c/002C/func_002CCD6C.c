#include "common.h"
#include "m2c_macros.h"

void func_002767F4();
typedef struct { s128 a, b; } Name;
s32 func_00276B68(s32, const Name *, s32, s32, f32);
f32 func_002773D4();
extern const f32 D_00635488;
extern const Name D_006FBEC0;

s32 func_002CCD6C(void *arg0) {
    Name key;
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_s1;
    s32 var_v0;

    f32 zero = 0.0f;
    if (M2C_FIELD(arg0, f32 *, 0x2B4) == zero) {
        temp_s1 = M2C_FIELD(arg0, s32 *, 0x298);
        key = D_006FBEC0;
        if (func_00276B68(temp_s1, &key, 0, 0, zero) != 0) {
            func_002767F4(temp_s1);
        }
        temp_f0 = func_002773D4(temp_s1, 0, 0);
        /* matching device: retain the initial store before the decrement. */
        M2C_FIELD(arg0, volatile f32 *, 0x2B8) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x2B8) = temp_f0 - D_00635488;
    }
    var_v0 = 1;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2B4) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x2B4) = temp_f1;
    if (!(M2C_FIELD(arg0, f32 *, 0x2B8) <= temp_f1)) {
        var_v0 = 0;
    }
    return var_v0;
}
