#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_0035AB88();
void func_00378100();
void func_003781D0();
void func_0037A6DC(void *, f32);
extern f32 D_00635488;
extern s32 D_006B65B0;
extern s32 D_0071B518;

void func_005FED54(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;
    void *o;
    void *q;
    f32 t;

    o = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(M2C_FIELD(o, void **, 0x5F0), void (**)(void *, s32), 0)((u8 *)o + 0x5F0, 0);
    t = M2C_FIELD(arg0, f32 *, 0x40) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x40) = t;
    q = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(q, f32 *, 0x608) < t && M2C_FIELD(q, u8 *, 0x60C) != 0) {
        temp_s0 = _Znwj(0x50);
        func_0035AB88(sp, &D_0071B518);
        func_00378100(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B65B0;
        func_0037A6DC((u8 *)temp_s0 + 0x40, 0.0f);
        func_003781D0(arg0, temp_s0);
    }
}
