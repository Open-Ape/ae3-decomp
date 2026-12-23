/* matching device: -Os -G0 --param max-pending-list-length=8 for instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void func_00334AD4(s32);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
s32 func_00350FA8(s32, s32);
typedef struct S S;
s32 func_00351218(S *);
extern const f32 D_00635484;
typedef struct { s128 lo, hi; } Key;
extern Key D_0070E920;
extern const s32 D_0070E940[2];
extern M2C_UNK D_0070E948;

s32 func_0059B12C(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, void **, 0x20);
    func_00345520(var_s0, -156.0f);
    func_00350FA8((s32)sp, (s32)&D_0070E948);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s0), sp, 5, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    s128 lo = D_0070E920.lo;
    s128 hi = D_0070E920.hi;
    /* matching device: load both halves before copying the key. */
    __asm__("" : "+r"(lo) : "r"(hi));
    M2C_FIELD(sp, s128 *, 0x30) = lo;
    M2C_FIELD(sp, s128 *, 0x40) = hi;
    M2C_FIELD(var_s1, s32 *, 0xB0) = (s32)(D_00635484 * 15.499998f * 0.016666666f);
    M2C_FIELD(var_s1, s32 *, 0xB4) = (s32)(D_00635484 * 30.499998f * 0.016666666f);
    func_00334AD4((s32)(sp + 0x30));
    M2C_FIELD(var_s1, s32 *, 0x2C) = (s32) D_0070E940[0];
    M2C_FIELD(var_s1, s32 *, 0x30) = (s32) D_0070E940[1];
    return func_00351218(var_s1);
}
