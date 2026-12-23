#include "common.h"
#include "m2c_macros.h"
void func_0020C0F8(f32, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void func_00332428();
s128 func_0033DCA4();
void *func_00344DA0();
M2C_UNK func_00344FF8();
void func_003452F8(M2C_UNK *, s128, M2C_UNK *, f32, f32);
M2C_UNK func_003497A8();
void func_00349B2C();
s32 func_00350FA8();
s32 func_00351218();
extern const f32 D_00635484;
typedef struct { s32 first, second; } State;
extern const State D_0070F9F0;
extern M2C_UNK D_0070F9F8;
extern M2C_UNK D_0070FA08;
extern M2C_UNK func_0057F64C;

s32 func_005A2FA4(void *arg0) {
    f32 zero = 0.0f;
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    M2C_UNK *var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x20);
    M2C_FIELD(var_s0, s32 *, 0x48C) = 0x1970;
    var_s2 = (void *)var_s0 + 0x3D0;
    {
        /* matching device: keep the store value in t6 until the address is ready. */
        register s32 value asm("t6") = (s32) M2C_FIELD(var_s0, s32 *, 0x840);
        __asm__("" : "+r"(value));
        M2C_FIELD(var_s1, s32 *, 0xB4) = value;
    }
    M2C_FIELD(var_s0, s32 *, 0x840) = 0x1A;
    func_00350FA8(sp, &D_0070F9F8);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s0), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    func_00332428((void *)var_s0 + 0x2E8, 9);
    func_00344FF8(var_s0, 5);
    M2C_FIELD(var_s0, f32 *, 0x24C) = zero;
    M2C_FIELD(var_s0, f32 *, 0x254) = zero;
    M2C_FIELD(var_s0, f32 *, 0x250) = zero;
    M2C_FIELD(var_s0, f32 *, 0x244) = zero;
    M2C_FIELD(var_s0, f32 *, 0x240) = zero;
    func_003452F8(var_s0, func_0033DCA4(var_s0), &func_0057F64C, -15.0f, 0.5f);
    func_0020C0F8(0.2f, 2.0f, 0.3f, 0.0f);
    M2C_FIELD(var_s1, f32 *, 0x58) = 3.0f;
    M2C_FIELD(var_s1, s32 *, 0x50) = (s32) (D_00635484 * 48.499996f * 0.016666666f);
    func_003497A8(var_s2, 0x18);
    func_00349B2C(var_s2, &D_0070FA08);
    M2C_FIELD(var_s1, State *, 0x30) = D_0070F9F0;
    return func_00351218(var_s1);
}
