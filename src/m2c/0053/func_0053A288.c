#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC();
void func_0038DAC8();
void func_0038DBF8(s32, f32, u8);
void func_0038FB6C(s32, f32, f32);

void func_0053A288(void *arg0, f32 fparg0) {
    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
    func_0038FB6C(M2C_FIELD(arg0, s32 *, 0), fparg0, 5.0f);
    if (fparg0 < 0.0f)
        func_0038DBF8(M2C_FIELD(arg0, s32 *, 0), 0.0f, 0);
    else
        func_0038DBF8(M2C_FIELD(arg0, s32 *, 0), fparg0, 0);
    if (!M2C_FIELD(arg0, u8 *, 8))
        func_0038DAC8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 4), 0xC);
}
