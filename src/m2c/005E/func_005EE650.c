#include "common.h"
#include "m2c_macros.h"

f32 func_0036DBF4(f32);
void func_0037A6DC(void *, f32);
f32 func_0037A6E4();
void func_0037A6FC(void *, f32);
void func_0037A738(void *, f32);
void func_0037FAF0(s32, f32);
f32 func_0037FE68();

void func_005EE650(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_s2;

    temp_s1 = arg0 + 0x40;
    temp_s2 = arg0 + 0x44;
    func_0037A738(temp_s1, 1.0f);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (func_0036DBF4(func_0037A6E4(temp_s1) * 0.125f) * 0.03f);
    func_0037A6DC((sp + 0x0), func_0037A6E4(temp_s2) + M2C_FIELD(arg0, f32 *, 0x48));
    M2C_FIELD(arg0, f32 *, 0x44) = M2C_FIELD(sp, f32 *, 0x0);
    func_0037A6FC(temp_s2, func_0037FE68(M2C_FIELD(arg0, s32 *, 0x14)));
    func_0037FAF0(M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x44));
}
