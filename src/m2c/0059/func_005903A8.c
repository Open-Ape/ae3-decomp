#include "common.h"
#include "m2c_macros.h"

void func_00168838(f32, f32);
void func_00168968(f32, f32, f32);
void func_00168AD8(f32, f32);
M2C_UNK func_0020C0F8(f32, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0();
void func_00345520(s16 *, f32);
M2C_UNK func_003497A8();
int func_00350970();
s32 func_00350FA8();
s32 func_00351218();
#ifdef VERSION_SCPS_15096
typedef f32 Vec __attribute__((vector_size(16)));
register Vec unit __asm__("vf0");

/* The Japanese version draws its random numbers inline. */
static inline f32 randomBetween(f32 low, f32 high)
{
    /* matching device: name the vector register; this folder is built without the VU0 option. */
    register Vec v __asm__("vf1");
    f32 x;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x * (high - low) + low;
}
#else
f32 func_0036F548(s16 *, f32, f32);
#endif
extern f32 D_00635484;
extern s16 D_00698E48;
typedef struct { s32 first, second; } State;
extern const State D_0070C3B8;
extern s16 D_0070C3C0;

void func_005903A8(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s16 *var_s0;
#ifndef VERSION_SCPS_15096
    s16 *var_s3;
#endif
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, s16 **, 0x20);
    M2C_FIELD(var_s0, s32 *, 0x48C) = 0x10C0;
    M2C_FIELD(var_s0, s32 *, 0x8B8) = 0;
#ifndef VERSION_SCPS_15096
    var_s3 = (void *)var_s0 + 0x3D0;
#endif
    M2C_FIELD(var_s0, s32 *, 0x840) = 0x28;
    func_00345520(var_s0, -312.0f);
    func_00350FA8(sp, &D_0070C3C0);
    func_0031AF8C(func_00344DA0(var_s0), sp, 8, 1.0f);
    M2C_FIELD(var_s1, _Bool *, 0x64) = 0;
    M2C_FIELD(var_s1, s32 *, 0x58) = (s32) (D_00635484 * 0.05f);
#ifdef VERSION_SCPS_15096
    M2C_FIELD(var_s1, s32 *, 0x5C) = (s32) (randomBetween(0.3f, 0.45f) * D_00635484);
#else
    M2C_FIELD(var_s1, s32 *, 0x5C) = (s32) (func_0036F548(&D_00698E48, 0.3f, 0.45f) * D_00635484);
#endif
    M2C_FIELD(var_s1, s32 *, 0x68) = (s32) (D_00635484 * 40.499996f * 0.016666666f);
    func_0020C0F8(0.5f, 3.0f, 0.3f, 0.0f);
    func_00168838(0.8f, 0.5f);
    func_00168AD8(0.5f, 0.6f);
    func_00168968(0.25f, 2.0f, -5.0f);
#ifdef VERSION_SCPS_15096
    func_003497A8((void *)var_s0 + 0x3D0, (func_00350970() == 0) ? 0x30 : 0x2A);
#else
    func_003497A8(var_s3, (func_00350970() == 0) ? 0x31 : 0x2B);
#endif
    M2C_FIELD(var_s1, State *, 0x30) = D_0070C3B8;
    func_00351218(var_s1);
}
