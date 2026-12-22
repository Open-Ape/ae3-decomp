#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00168A3C();
M2C_UNK func_00349B2C(void *, M2C_UNK *);
s32 func_0034AB70();
M2C_UNK func_0034F1C8();
f32 func_0036F548(M2C_UNK *, f32, f32);
extern M2C_UNK D_00698E48;
extern M2C_UNK D_0070EDF0;

void func_0059D7F8(void *arg0) {
    f32 var_f1;
    s32 temp_t6;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    if (M2C_FIELD(arg0, s8 *, 0x1D3) != 0) {
        func_0034F1C8(arg0);
    }
    if ((func_0034AB70() == 0) && ((temp_t6 = M2C_FIELD(arg0, s32 *, 0x180), (temp_t6 == 2)) || (temp_t6 == 3))) {
        M2C_FIELD(temp_s1, s32 *, 0x820) = 0;
        M2C_FIELD(temp_s1, s32 *, 0x828) = 2;
        M2C_FIELD(temp_s1, s32 *, 0x824) = 2;
        var_f1 = func_0036F548(&D_00698E48, 0.3f, 0.42f);
        if (M2C_FIELD(arg0, s32 *, 0x180) == 3) {
            var_f1 += 0.2f;
        }
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) * var_f1);
        func_00168A3C();
        func_00349B2C(temp_s1 + 0x3D0, &D_0070EDF0);
    }
}
