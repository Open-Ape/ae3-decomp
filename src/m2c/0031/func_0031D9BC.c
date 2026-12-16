#include "common.h"
#include "m2c_macros.h"

f32 func_0031DFAC(void *, f32);
void *func_0032176C();

void func_0031D9BC(void *arg0, void *arg1) {
    f32 temp_f0;

    if (arg1 != 0) {
        if (arg1 == func_0032176C()) {
            f32 zero = 0.0f;
            temp_f0 = func_0031DFAC(arg0, zero);
            M2C_FIELD(arg0, f32 *, 0x230) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x238) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x224) = zero;
            M2C_FIELD(arg0, f32 *, 0x234) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x220) = zero;
        }
        M2C_FIELD(arg0, s8 *, 0x4EC) = 1;
    }
    f32 reset = 0.0f;
    M2C_FIELD(arg0, s8 *, 0x4D8) = 0;
    M2C_FIELD(arg0, f32 *, 0x4A4) = reset;
    M2C_FIELD(arg0, f32 *, 0x4AC) = reset;
    M2C_FIELD(arg0, f32 *, 0x4A8) = reset;
    M2C_FIELD(arg0, f32 *, 0x49C) = reset;
    M2C_FIELD(arg0, f32 *, 0x498) = reset;
    M2C_FIELD(arg0, f32 *, 0x4BC) = 4.5f;
    M2C_FIELD(arg0, f32 *, 0x4C4) = 4.5f;
    M2C_FIELD(arg0, f32 *, 0x4B4) = reset;
    M2C_FIELD(arg0, f32 *, 0x4C0) = 4.5f;
    M2C_FIELD(arg0, f32 *, 0x4B0) = reset;
}
