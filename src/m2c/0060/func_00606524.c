#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
s32 func_0035AB88();
s32 func_00378100();
void func_003781D0();
void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4();
void func_0037A738(s32, f32);
s32 func_0037E060();
extern s32 D_006B62F0;
extern s32 D_0071B180;
extern s32 D_0071BCB0;

void func_00606524(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0_2;
    f32 temp_f20;
    s32 temp_s0;

    temp_s0 = (s32)(arg0 + 0x40);
    func_0037A738(temp_s0, 1.0f);
    func_0037A738(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14) + 0x650, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x44) == 0) {
        temp_f20 = func_0037A6E4(temp_s0);
        if (func_0037A6E4(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14) + 0x650) < temp_f20) {
            M2C_FIELD(arg0, u8 *, 0x44) = 1U;
        }
    }
    if (func_0037E060(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14) + 0x864, &D_0071BCB0) != 0) {
        temp_s0_2 = _Znwj(0x50);
        func_0035AB88(sp, &D_0071B180);
        func_00378100(temp_s0_2, sp);
        *temp_s0_2 = &D_006B62F0;
        func_0037A6DC((f32 *)((u8 *)temp_s0_2 + 0x40), 0.0f);
        func_003781D0(arg0, temp_s0_2);
    }
}
