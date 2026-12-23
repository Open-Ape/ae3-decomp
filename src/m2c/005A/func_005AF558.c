#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void *func_00344DA0(void *);
s32 func_003497A8();
s32 func_00350FA8();
s32 func_00351218();
extern s32 D_00711270[];
extern s32 D_00711278;

s32 func_005AF558(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x18;
    func_00350FA8(sp, &D_00711278);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 2, 1.4f), void **, 0x140), s32 *, 0x40) = 1;
    func_003497A8(temp_s0 + 0x3D0, 5);
    {
        s32 a = D_00711270[0];
        s32 c = D_00711270[1];
        M2C_FIELD(arg0, s32 *, 0x2c) = a;
        M2C_FIELD(arg0, s32 *, 0x30) = c;
    }
    return func_00351218(arg0);
}
