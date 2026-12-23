#include "common.h"
#include "m2c_macros.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4sf SetY(v4sf v, f32 y)
{
    v4si low;
    /* matching device: interleave the new Y with X before restoring Z and W. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

typedef f32 (*Ease)(f32);

static inline f32 ClampStart(f32 time, f32 limit)
{
    f32 result;
    /* matching device: retain the hardware minimum for constant times. */
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(time), "f"(limit));
    return result;
}

/* Layout inferred from the descriptor calls and state updates. */
typedef struct { f32 start, end, rate; } Params;
typedef struct { s128 text[2]; Params params; } Name;
typedef struct { void *first, *second; } State;

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
f32 func_003317FC(f32);
void *func_00344DA0(void *);
void func_00349B2C(void *, const char *);
s32 func_00350988(void);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
f32 func_0044C3A8(v4sf);
void func_001653D0(u16 *);
void *func_00165578(void *, s128 *, s128);
s32 func_00323F70(void *);
s128 func_003451A0(void *);
void Octaword_fromText(void *, const char *);
extern const char D_00709EE0[], D_00709F60[], D_00709F78[], D_00709F90[];
extern const State D_00709F58;
f32 func_0057F644(f32);

s32 func_005821F8(void *self)
{
    Name name;
    Params params;
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
    M2C_FIELD(body, s32 *, 0x48C) = 0xD3F0;
    M2C_FIELD(body, s32 *, 0x8B8) = 0;
    M2C_FIELD(body, s32 *, 0x840) = 0x2B;
    M2C_FIELD(body, s32 *, 0x84C) = 8;
    /* matching device: direct the initial vector transfer to vf1. */
    register v4sf v asm("vf1") = (v4sf)func_003451A0(body);
    v = __builtin_mips5900_vmulf(15, v, 0.5f, v);
    v = __builtin_mips5900_vmulf(15, v, M2C_FIELD(body, f32 *, 0x464), v);
    v4sf flat = SetY(v, 0.0f);
    M2C_FIELD(body, v4sf *, 0x220) = M2C_FIELD(body, v4sf *, 0x230) =
        M2C_FIELD(body, v4sf *, 0x210) = flat;
    M2C_FIELD(body, f32 *, 0x200) = M2C_FIELD(body, f32 *, 0x204) = 0.0f;
    f32 speed = func_0044C3A8(v);
    M2C_FIELD(body, f32 *, 0x250) = M2C_FIELD(body, f32 *, 0x254) =
        M2C_FIELD(body, f32 *, 0x24C) = speed;
    M2C_FIELD(body, f32 *, 0x240) = M2C_FIELD(body, f32 *, 0x244) = 0.0f;
    M2C_FIELD(self, f32 *, 0x38) = 0.0f;
    M2C_FIELD(self, u8 *, 0x36) = M2C_FIELD(body, f32 *, 0x330) <= 30.0f;

    func_0031ADC4(&params, 1.0f, 24.0f);
    func_00350F54((s32)&name, (s32)D_00709EE0, &params);
    void *node = func_0031AF8C(func_00344DA0(body), &name, 0, 1.0f);
    M2C_FIELD(M2C_FIELD(node, void **, 0x140), s32 *, 0x40) = 1;
    if (func_00350988() == 3) {
        u16 handle[2];
        s128 key[2];
        Octaword_fromText(key, D_00709F60);
        v4sf pos = SetY(M2C_FIELD(body, v4sf *, 0x20), M2C_FIELD(body, f32 *, 0x5C));
        func_00165578(handle, key, (s128)pos);
        func_001653D0(handle);
    }
    func_00349B2C(body + 0x3D0, D_00709F78);
    func_00349B2C(body + 0x3D0, D_00709F90);

    M2C_FIELD(body, f32 *, 0x144) = 0.0f;
    M2C_FIELD(body, f32 *, 0x158) = M2C_FIELD(body, f32 *, 0x154);
    M2C_FIELD(body, f32 *, 0x15C) = 6.2831845f;
    M2C_FIELD(body, f32 *, 0x144) = ClampStart(0.0f, 0.4f);
    M2C_FIELD(body, Ease *, 0x14C) = func_003317FC;
    M2C_FIELD(body, s32 *, 0x150) = 1;
    M2C_FIELD(body, f32 *, 0x148) = 0.4f;
    void *owner = M2C_FIELD(body, void **, 4);
    f32 limit = func_00323F70(owner) ? 1.9f : 2.0f;
    /* After the join no register holds 0.0f, so a local keeps the stores in f1
     * (a constant store would be sw zero). Order found by hill climbing. */
    f32 zero = 0.0f;
    M2C_FIELD(self, f32 *, 0x3C) = zero;
    M2C_FIELD(self, f32 *, 0x48) = zero;
    M2C_FIELD(self, f32 *, 0x4C) = zero;
    M2C_FIELD(self, f32 *, 0x50) = limit;
    M2C_FIELD(self, f32 *, 0x40) = 0.4f;
    M2C_FIELD(self, f32 *, 0x3C) = ClampStart(zero, 0.4f);
    M2C_FIELD(self, Ease *, 0x44) = func_0057F644;
    M2C_FIELD(self, State *, 0x2C) = D_00709F58;
    return func_00351218(self);
}
