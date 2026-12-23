#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *func_0031AF8C(void *, void *, s32, f32);
void func_00323938();
void func_00344798();
void *func_00344DA0(void *);
void func_00345520(void *, f32);
int func_00350970();
s32 func_00350FA8();
s32 func_00351218();
extern const Pair D_00710F78;
extern M2C_UNK D_00710F80;

s32 func_005AD9EC(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    f32 var_f20;
    void *temp_s0;

    var_f20 = 2.0f;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1810;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 1;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x1D;
    func_00344798(temp_s0);
    func_00323938(M2C_FIELD(temp_s0, s32 *, 4), 0);
    func_00345520(temp_s0, 0.0f);
    if (func_00350970() != 0) {
        var_f20 = 1.0f;
    }
    func_00350FA8(sp, &D_00710F80);
    func_0031AF8C(func_00344DA0(temp_s0), sp, 6, var_f20);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00710F78;
    return func_00351218(arg0);
}
