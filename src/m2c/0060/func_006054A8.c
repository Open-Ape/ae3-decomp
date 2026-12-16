#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_0035AB88();
void func_00378100();
void func_003781D0();
void func_0037A738(void *, f32);
f32 func_0037A6E4(void *);
extern f32 D_00635488;
extern s32 D_006B6018;
extern s32 D_0071B060;

void func_006054A8(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;
    void *o;
    void *q;
    f32 t;

    o = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(M2C_FIELD(o, void **, 0x5F0), void (**)(void *, s32), 0)((u8 *)o + 0x5F0, 1);
    func_0037A738((u8 *)arg0 + 0x40, 1.0f);
    t = func_0037A6E4((u8 *)arg0 + 0x40);
    q = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(q, f32 *, 0x608) < t && !M2C_FIELD(q, u8 *, 0x60C) && !M2C_FIELD(q, u8 *, 0x3D1)) {
        temp_s0 = _Znwj(0x50);
        func_0035AB88(sp, &D_0071B060);
        func_00378100(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &D_006B6018;
        M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
        func_003781D0(arg0, temp_s0);
    }
}
