#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_0035AB88();
void func_00378100();
void func_003781D0();
void func_0037A6DC(void *, f32);
void func_0037A738(void *, f32);
extern s32 D_006B53E8;
extern s32 D_00718C50;

void func_005E0FDC(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;

    func_0037A738(arg0 + 0x40, 1.0f);
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0x18C) != 0) {
        temp_s0 = _Znwj(0x50);
        func_0035AB88(sp, &D_00718C50);
        func_00378100(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B53E8;
        func_0037A6DC(temp_s0 + 0x44, 0.0f);
        M2C_FIELD(temp_s0, s8 *, 0x40) = 0;
        func_003781D0(arg0, temp_s0);
    }
}
