#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void func_0023C898(s32, f32);
f32 func_0023CAE8();
s32 func_0035AB88();
s32 func_00378100();
void func_003781D0();
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4();
void func_0037A738(void *, f32);
extern s32 D_006B6360;
extern s32 D_0071B168;

void func_00603F48(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0_2;
    f32 temp_f20;
    s32 temp_s1;
    void *temp_s0;

    temp_s0 = arg0 + 0x40;
    func_0037A738(temp_s0, 1.0f);
    temp_s1 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), void **, 0x64C), s32 *, 0xFC);
    func_0023C898(temp_s1, func_0037A6E4(temp_s0));
    temp_f20 = func_0037A6E4(temp_s0);
    if (func_0023CAE8(temp_s1, 0) < temp_f20) {
        temp_s0_2 = _Znwj(0x50);
        func_0035AB88(sp, &D_0071B168);
        func_00378100(temp_s0_2, sp);
        *temp_s0_2 = &D_006B6360;
        func_0037A6DC((f32 *)((u8 *)temp_s0_2 + 0x40), 0.0f);
        func_003781D0(arg0, temp_s0_2);
    }
}
