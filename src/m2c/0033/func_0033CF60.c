#include "common.h"
#include "m2c_macros.h"
void func_00168838(f32, f32);
void func_00168888(f32, f32);
void func_00168968(f32, f32, f32);
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void func_00332428();
M2C_UNK func_003438A4();
void * func_00344DA0();
void func_00344FA0();
M2C_UNK func_0034683C();
void func_00349778(void *, s32, M2C_UNK, f32);
int func_00350988();
s32 func_00350FA8();
s32 func_00351218();
typedef struct { s32 x, y; } Pair;
/* matching device: constrain load placement for D_00710478. */
extern const Pair D_00710478;

s32 func_0033CF60(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 temp_t6;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(var_s0, s32 *, 0x48C) = 0x9371;
    if (func_00350988() != 0) {
        M2C_FIELD(var_s0, s32 *, 0x414) = 1;
        func_0034683C(var_s0);
    }
    func_003438A4(var_s0, 1, 0);
    M2C_FIELD(var_s0, s32 *, 0x8B8) = 0;
    M2C_FIELD(var_s0, s32 *, 0x840) = 0xF;
    func_00344FA0(var_s0);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s0, void **, 0x2E4), void **, 4), s32 *, 0xC) = 0;
    func_00350FA8(sp, M2C_FIELD(var_s1, void **, 0x38));
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s0), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    func_00332428(var_s0 + 0x2E8, 9);
    temp_t6 = M2C_FIELD(var_s1, s32 *, 0x3C);
    if (temp_t6 != -1) {
        func_00349778(var_s0 + 0x3D0, temp_t6, 3, 0.2f);
    }
    func_00168838(0.2f, 0.5f);
    func_00168888(1.03f, 1.05f);
    func_00168968(0.3f, -5.0f, 5.0f);
    M2C_FIELD(M2C_FIELD(var_s1, void **, 0), void (**)(void *), 0x14)(var_s1);
    M2C_FIELD(var_s1, Pair *, 0x2C) = D_00710478;
    return func_00351218(var_s1);
}
