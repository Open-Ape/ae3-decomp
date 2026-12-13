#include "common.h"
#include "m2c_macros.h"

s32 func_00177550();                     /* extern */
s32 func_00177624();                     /* extern */
s32 func_0017799C();                     /* extern */
s32 func_00177C60();                     /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);         /* extern */
extern M2C_UNK D_00698E48;


s32 func_0017819C(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 upper;
    u32 temp_t6;
    void *temp_t7;

    upper = 1.0f;
    temp_t7 = M2C_FIELD(arg0, void **, 8);
    M2C_FIELD(temp_t7, s8 *, 0x60) = 0;
    M2C_FIELD(temp_t7, s8 *, 0xB4) = 0;
    temp_f0 = func_0036F548(&D_00698E48, 0.0f, upper);
    temp_t6 = M2C_FIELD(arg0, u32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x594) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x598) = temp_f0;
    switch (temp_t6) {
    case 1:
        return func_00177550(arg0, arg1);
    case 2:
        return func_0017799C(arg0, arg1);
    case 3:
        return func_00177C60(arg0, arg1);
    case 0:
    case 4:
        return func_00177624(arg0, arg1);
    case 5:
    case 6:
    default:
        return 0;
    }
}
