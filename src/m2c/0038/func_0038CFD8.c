#include "common.h"
#include "m2c_macros.h"
void func_0038D9CC();
void func_0038DBF8(void **, u8, f32);
void func_0038EFC8(void **, f32);
extern f32 D_00745EA4;

void func_0038CFD8(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0xC;
    if (M2C_FIELD(arg0, u8 *, 0) != 0) {
        func_0038D9CC(*(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), 0xC);
        func_0038DBF8(*(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), 0, M2C_FIELD(arg0, f32 *, 8));
        func_0038EFC8(*(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), D_00745EA4);
        if ((M2C_FIELD(**(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), f32 *, 8) - 1.0f) <= D_00745EA4) {
            D_00745EA4 = 0.0f;
        } else {
            D_00745EA4 += 1.0f;
        }
    }
}
