#include "common.h"
#include "m2c_macros.h"

void func_0020AE70();
extern M2C_UNK D_006B0568;
extern M2C_UNK D_006FA1E0;

void func_00545FBC(void *arg0, s32 arg1, s128 arg2, s128 arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    func_0020AE70(arg0, &D_006FA1E0, 0xA0, arg1, 4);
    M2C_FIELD(arg0, s128 *, 0x60) = arg2;
    M2C_FIELD(arg0, s128 *, 0x70) = arg3;
    M2C_FIELD(arg0, f32 *, 0x80) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x84) = fparg1;
    M2C_FIELD(arg0, f32 *, 0x88) = fparg2;
    M2C_FIELD(arg0, f32 *, 0x8C) = fparg3;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0568;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
}
