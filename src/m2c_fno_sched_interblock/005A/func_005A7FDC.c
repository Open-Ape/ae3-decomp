/* matching device: -fno-sched-interblock for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void func_00332428();
s128 func_0033DCA4(void *);
void func_00344798();
void * func_00344DA0();
void func_00344FF8();
void func_003452F8(void *, s128, f32 (*)(f32), f32, f32);
s32 func_00350FA8();
s32 func_00351218();
s32 func_00355A50(void *, s128, f32);
typedef struct { s32 a, b; } State;
extern State D_00710660;
extern M2C_UNK D_00710668;
extern M2C_UNK D_00710678;
f32 func_003317FC(f32);

s32 func_005A7FDC(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_a1;
    s128 temp_v0;
    u8 * temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x48C) = 0x1140;
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0x1A;
    func_00344798(temp_s1);
    M2C_FIELD(temp_s1, u8 *, 0x850) = (u8) M2C_FIELD(arg0, u8 *, 0x34);
    temp_v0 = func_0033DCA4(temp_s1);
    {
        /* matching device: keep the a1 argument live during call setup. */
        __typeof__(temp_v0) arg = temp_v0;
        __asm__("" : "+r"(arg) : "r"(temp_s1 + 0xE0));
        func_00355A50(temp_s1 + 0xE0, arg, 31.415922f);
    }
    func_003452F8(temp_s1, temp_v0, &func_003317FC, -11.0f, 0.5f);
    var_a1 = &D_00710668;
    if (M2C_FIELD(arg0, u8 *, 0x34) == 0) {
        var_a1 = &D_00710678;
    }
    func_00350FA8(sp, var_a1);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s1), sp, 5, 1.4f), void **, 0x140), s32 *, 0x40) = 1;
    func_00332428(temp_s1 + 0x2E8, 9);
    func_00344FF8(temp_s1, 4);
    s32 first = D_00710660.a;
    s32 second = D_00710660.b;
    M2C_FIELD(arg0, s32 *, 0x2C) = first;
    M2C_FIELD(arg0, s32 *, 0x30) = second;
    return func_00351218(arg0);
}
