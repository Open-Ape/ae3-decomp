#include "common.h"
#include "m2c_macros.h"

void func_0031AD24();
void *func_0031AF8C(void *, void *, s32, f32);
void func_00344760();
void *func_00344DA0(void *);
void func_003466E4();
int func_00350970();
int func_00350988();
s32 func_00350F10();
s32 func_00350FA8();
s32 func_00351218();
typedef struct { s32 a, b; } Pair;
extern const Pair D_00710438;
extern M2C_UNK D_00710440;
extern M2C_UNK D_00710450;

s32 func_005A79DC(void *arg0) {
    u8 sp[0x60] __attribute__((aligned(16)));
    void *result;
    void *temp_s1;

    s32 on = 1;
    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = on;
    M2C_FIELD(temp_s1, s32 *, 0x8B8) = 0;
    func_0031AD24((sp + 0x20));
    if (func_00350F10(sp, &D_00710440) != 0) {
        result = func_0031AF8C(func_00344DA0(temp_s1), sp, 0, 1.0f);
    } else {
        func_00350FA8((sp + 0x30), &D_00710450);
        result = func_0031AF8C(func_00344DA0(temp_s1), sp + 0x30, 0, 1.0f);
    }
    M2C_FIELD(M2C_FIELD(result, void **, 0x140), s32 *, 0x40) = on;
    if (func_00350988() == 0) {
        /* matching device: keep the argument setup on the taken path. */
        __asm__ volatile("" : "+r"(temp_s1));
        func_00344760(temp_s1);
        if (func_00350970() == 0) {
            func_003466E4(temp_s1, 0, 1);
        }
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00710438;
    return func_00351218(arg0);
}
