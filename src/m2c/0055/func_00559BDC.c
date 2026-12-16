#include "common.h"
#include "m2c_macros.h"

void func_002767F4();
typedef struct { s128 a, b; } Name;
s32 func_00276B68(s32, const Name *, s32, s32, f32);
f32 func_002773D4();
extern f32 D_00635488;
extern const Name D_00704C70;

s32 func_00559BDC(void *arg0) {
    Name key;
    f32 temp_f0;
    f32 temp_f1;
    s32 temp_s1;
    s32 var_v0;

    temp_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14);
    if (M2C_FIELD(arg0, f32 *, 0x40) < 0.0f) {
        key = D_00704C70;
        if (func_00276B68(temp_s1, &key, 0, 0, 0.5f) != 0) {
            func_002767F4(temp_s1);
        }
        temp_f0 = func_002773D4(temp_s1, 0, 0);
        M2C_FIELD(arg0, f32 *, 0x40) = 0.5f;
        M2C_FIELD(arg0, f32 *, 0x44) = temp_f0;
    }
    var_v0 = 2;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x40) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x40) = temp_f1;
    if (!(M2C_FIELD(arg0, f32 *, 0x44) <= temp_f1)) {
        var_v0 = 0;
    }
    return var_v0;
}
