/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void *func_00344DA0(void *);
s32 func_00350FA8();
s32 func_00351218();
extern s32 D_0070CAA8[];
extern s32 D_0070CAB0;

s32 func_00591DA0(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;
    void *t;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    t = M2C_FIELD(arg0, void **, 0x2C);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1040;
    {
        void **sub = (void **)((u8 *)t + 0x40);
        void **vt = *sub;
        M2C_FIELD(t, void **, 0x44) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x840) = 0x13;
        ((void (*)(void *))vt[1])(sub);
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    func_00350FA8(sp, &D_0070CAB0);
    func_0031AF8C(func_00344DA0(temp_s0), sp, 0, 1.0f);
    {
        s32 a = D_0070CAA8[0];
        s32 c = D_0070CAA8[1];
        M2C_FIELD(arg0, s32 *, 0x30) = a;
        M2C_FIELD(arg0, s32 *, 0x34) = c;
    }
    return func_00351218(arg0);
}
