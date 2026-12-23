#include "common.h"
#include "m2c_macros.h"

#include "m2c_ee_packed.h"
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use VU0 registers for vector arithmetic; vf0 supplies the zero vector. */
register v4sf unit asm("vf0");

static inline v4sf setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (v4sf)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline v4sf negate(v4sf v)
{
    v4sf zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline v4sf add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline s128 vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Layout inferred from the descriptor calls and state updates. */
struct Params { f32 start, end, rate; };
struct Name { s128 text[2]; Params params; };
struct Self;
typedef s32 (Self::*State)();

extern "C" {
void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
f32 func_003317FC(f32);
void func_00332428(void *, s32);
s32 func_00343800(void *);
void *func_00344D90(void *);
void *func_00344DA0(void *);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
extern void *D_006971D8;
extern const char D_0070E278[];
extern const State D_0070E270;
/* matching device: the third argument is an easing function here. */
void func_003452F8(void *, v4sf, f32 (*)(f32), f32, f32);
/* matching device: float vector parameters here. */
void func_00349344(void *, v4sf, v4sf, f32);
}

extern "C" s32 func_005979B0(void *self)
{
    Name name;
    Params params;
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
    if (D_006971D8) {
        M2C_FIELD(D_006971D8, f32 *, 0xDC) = 0.0f;
        M2C_FIELD(D_006971D8, f32 *, 0xE0) = 0.4f;
    }
    M2C_FIELD(body, f32 *, 0x104) = M2C_FIELD(body, f32 *, 0x108) =
        M2C_FIELD(body, f32 *, 0x100);
    M2C_FIELD(body, s32 *, 0xF0) = M2C_FIELD(body, s32 *, 0xF4) = 0;
    func_00332428(body + 0x2E8, 8);

    v4sf origin = M2C_FIELD(body, v4sf *, 0x8E0);
    v4sf pos = setY(M2C_FIELD(body, s128 *, 0x20), M2C_FIELD(body, f32 *, 0x5C));
    v4sf v = setY((s128)__builtin_mips5900_vsub(15, pos, origin, pos), 0.0f);
    v4sf sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1));
    v4sf dir = __builtin_mips5900_vmulf(15, v, inv, v);
    if (!func_00343800(body)) {
        M2C_FIELD(body, s32 *, 0x48C) = 0x1040;
        func_0031ADC4(&params, 2.0f, 0.0f);
        func_00350F54((s32)&name, (s32)D_0070E278, &params);
        void *node = func_0031AF8C(func_00344DA0(body), &name, 3, 1.0f);
        M2C_FIELD(M2C_FIELD(node, void **, 0x140), s32 *, 0x40) = 1;
    } else {
        M2C_FIELD(self, s128 *, 0x40) = vector(0.0f, 3.0f, 0.0f, 0.0f);
        M2C_FIELD(body, s32 *, 0x48C) = 0x1000;
        void *model = M2C_FIELD(func_00344D90(body), void **, 8);
        M2C_FIELD(M2C_FIELD(model, void **, 0x148), f32 *, 0x34) = -0.15f;
        model = M2C_FIELD(func_00344D90(body), void **, 8);
        void *track = M2C_FIELD(model, void **, 0x148);
        M2C_FIELD(track, s32 *, 0x3C) = M2C_FIELD(track, s32 *, 0x38) = 6;
    }
    func_003452F8(body, dir, func_003317FC, 2.0f, 0.3f);
    func_00349344(body + 0x3D0, add(origin, (v4sf)vector(0.0f, 3.0f, 0.0f, 0.0f)), negate(dir), 1.0f);
    M2C_FIELD(self, State *, 0x2C) = D_0070E270;
    return func_00351218(self);
}
