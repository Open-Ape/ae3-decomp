#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697004;

void func_0031ACF4(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
    M2C_FIELD(arg0, f32 *, 8) = 1.0f;
}

void func_0031AD24(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
    M2C_FIELD(arg0, f32 *, 8) = 1.0f;
}

void func_0031AD9C(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (D_00697004 * fparg1);
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}

void func_0031ADC4(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (D_00697004 * fparg1);
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}
