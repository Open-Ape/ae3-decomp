#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_0020BC3C(s32, M2C_UNK, f32);
s32 func_003216BC();
s32 func_0035AB88();
void func_00378100();
void func_003781D0();
void func_0037A6DC(void *, f32);
void func_0037A738(void *, f32);
extern s32 D_006B5750;
extern s32 D_00719438;

void func_005E7510(void *arg0) {
    u8 sp[0x20];
    void *temp_s0_2;
    s32 var_t7;
    void *temp_s0;

    func_0037A738(arg0 + 0x40, 1.0f);
    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    var_t7 = 1;
    if (!(M2C_FIELD(temp_s0, f32 *, 0x1D4) > 0.1f)) {
        var_t7 = 0;
    }
    if (!(var_t7 & 0xFF)) {
        func_0020BC3C(func_003216BC(), 0, M2C_FIELD(temp_s0, f32 *, 0xE0));
        temp_s0_2 = _Znwj(0x50);
        func_0035AB88(sp, &D_00719438);
        func_00378100(temp_s0_2, sp);
        *(void **)temp_s0_2 = &D_006B5750;
        func_0037A6DC(temp_s0_2 + 0x40, 0);
        func_003781D0(arg0, temp_s0_2);
    }
}
