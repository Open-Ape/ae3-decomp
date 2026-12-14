#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_0035AB88();
s32 func_00378100();
void func_003781D0();
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4();
void func_0037A738(void *, f32);
s32 func_0037FF6C();
extern s32 D_006B5C48;
extern s32 D_0071A260;

void func_005EE8D0(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0_2;
    void *temp_s0;

    temp_s0 = arg0 + 0x40;
    func_0037A738(temp_s0, 1.0f);
    if (func_0037A6E4(temp_s0) > 1.0f) {
        if (func_0037FF6C(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14)) != 0) {
            temp_s0_2 = _Znwj(0x60);
            func_0035AB88(sp, &D_0071A260);
            func_00378100(temp_s0_2, sp);
            *temp_s0_2 = &D_006B5C48;
            func_0037A6DC((f32 *)((u8 *)temp_s0_2 + 0x40), 0.0f);
            func_003781D0(arg0, temp_s0_2);
        }
    }
}
