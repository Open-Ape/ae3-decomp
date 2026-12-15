#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_0035AB88();
void func_00378100();
void func_003781D0();
void func_0037A6DC(void *, f32);
void func_0037A738(void *, f32);
f32 func_0037A6E4(void *);
extern s32 D_006B68D0;
extern s32 D_0071BAB0;

void func_00604074(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;
    f32 v;

    func_0037A738((u8 *)arg0 + 0x40, 1.0f);
    v = func_0037A6E4((u8 *)arg0 + 0x40);
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), f32 *, 0x3D4) < v) {
        temp_s0 = _Znwj(0x50);
        func_0035AB88(sp, &D_0071BAB0);
        func_00378100(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B68D0;
        func_0037A6DC((u8 *)temp_s0 + 0x40, 0.0f);
        M2C_FIELD(temp_s0, s8 *, 0x44) = 0;
        func_003781D0(arg0, temp_s0);
    }
}
