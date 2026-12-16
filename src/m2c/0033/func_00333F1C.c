#include "common.h"
#include "m2c_macros.h"

void func_00344534(void *, s32);

void func_00333F1C(void *arg0) {
    void *child = M2C_FIELD(arg0, void **, 0x6C);
    M2C_FIELD(arg0, f32 *, 0x94) = 0.523598671f;
    M2C_FIELD(arg0, f32 *, 0x9C) = 0.2f;
    M2C_FIELD(arg0, f32 *, 0x98) = 0.2f;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    func_00344534(child, 0);
}
