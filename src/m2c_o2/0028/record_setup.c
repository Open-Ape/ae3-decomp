#include "common.h"
#include "m2c_macros.h"

void *func_00285D80(void);
extern s32 D_0064AE10;

void func_00285EEC(s128 arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    void *temp_v0;

    temp_v0 = func_00285D80();
    M2C_FIELD(temp_v0, s32 *, 0x80) = (s32) D_0064AE10;
    M2C_FIELD(temp_v0, s128 *, 0x20) = arg0;
    M2C_FIELD(temp_v0, f32 *, 8) = fparg1;
    M2C_FIELD(temp_v0, f32 *, 4) = fparg0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0) = 3;
}

void func_00285F58(s128 arg0, s128 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    void *temp_v0;

    temp_v0 = func_00285D80();
    M2C_FIELD(temp_v0, s128 *, 0x20) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x80) = (s32) D_0064AE10;
    M2C_FIELD(temp_v0, s128 *, 0x30) = arg1;
    M2C_FIELD(temp_v0, f32 *, 0x10) = fparg0;
    M2C_FIELD(temp_v0, f32 *, 0x14) = fparg1;
    M2C_FIELD(temp_v0, s32 *, 0xC) = arg2;
    M2C_FIELD(temp_v0, s32 *, 0) = 2;
}
