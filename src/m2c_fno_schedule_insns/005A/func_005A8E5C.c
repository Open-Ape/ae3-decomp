#include "common.h"
#include "m2c_macros.h"
void func_0020C0F8(f32, f32, f32, f32);
void func_0031ADC4(M2C_UNK *, f32, f32);
void func_0031AE0C(M2C_UNK *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
typedef struct { s128 lo, hi; } Name;
const Name *func_0034367C(void *, const char *, s32);
void * func_00344DA0();
void func_00348C24();
void func_00349B2C(void *, const char *);
s32 func_00350F54();
s32 func_00351218();
f32 func_0044C3A8(s128);
u128 func_0047DACC(u128, f32);
extern const char D_00710748;
extern M2C_UNK D_007107D0;
typedef struct { s32 a,b; } State;
extern const State D_007107F8;
extern M2C_UNK D_00710800;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: preserve the order of the two state loads before register allocation. */
s32 func_005A8E5C(void *arg0) {
    f32 zero = 0.0f;

    u8 sp[0x70] __attribute__((aligned(16)));
    const Name *temp_s1;
    f32 temp_f0;
    s128 temp_v0;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x20);
    temp_v0 = func_0047DACC(0, zero);
    M2C_FIELD(temp_s2, s128 *, 0x220) = temp_v0;
    M2C_FIELD(temp_s2, s128 *, 0x210) = temp_v0;
    M2C_FIELD(temp_s2, s128 *, 0x230) = temp_v0;
    M2C_FIELD(temp_s2, f32 *, 0x204) = zero;
    M2C_FIELD(temp_s2, f32 *, 0x200) = zero;
    temp_f0 = func_0044C3A8(0);
    M2C_FIELD(temp_s2, f32 *, 0x240) = zero;
    M2C_FIELD(temp_s2, f32 *, 0x250) = temp_f0;
    M2C_FIELD(temp_s2, f32 *, 0x24C) = temp_f0;
    M2C_FIELD(temp_s2, f32 *, 0x254) = temp_f0;
    M2C_FIELD(temp_s2, f32 *, 0x244) = zero;
    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        temp_s1 = func_0034367C(temp_s2, (const char *)&D_00710800, -1);
        func_0031AE0C(&M2C_FIELD(sp, M2C_UNK *, 0x30), 1.0f, 1.0f, 18.0f);
        func_00350F54(sp, temp_s1, &M2C_FIELD(sp, M2C_UNK *, 0x30));
        M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s2), sp, 1, 2.0f), void **, 0x140), s32 *, 0x40) = 1;
    } else {
        func_0031ADC4(&M2C_FIELD(sp, M2C_UNK *, 0x30), 1.0f, 12.0f);
        func_00350F54(&M2C_FIELD(sp, M2C_UNK *, 0x40), &D_007107D0, &M2C_FIELD(sp, M2C_UNK *, 0x30));
        M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s2), &M2C_FIELD(sp, M2C_UNK *, 0x40), 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
        func_00349B2C(temp_s2 + 0x3D0, &D_00710748);
    }
    func_00348C24(temp_s2 + 0x3D0, 3);
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    func_0020C0F8(0.1f, 1.0f, 0.3f, 0.0f);
    s32 a = D_007107F8.a;
    s32 b = D_007107F8.b;

    M2C_FIELD(arg0, s32 *, 0x2C) = a;
    M2C_FIELD(arg0, s32 *, 0x30) = b;
    return func_00351218(arg0);
}
