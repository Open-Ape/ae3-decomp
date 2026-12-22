#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x370];
    u8 sound[0xA0];
    s32 flags;
};
struct Impact {
    void (**vtable)(Impact *);
    u8 pad4[12];
    s128 position;
    u8 pad20[0x4C];
    Body *body;
    u8 pad70[12];
    s32 type;
};
struct Effect { u8 pad[8]; f32 scale; };

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec sumXYZ(Vec p)
{
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    return __builtin_mips5900_vaddbc(15, p, p, 4, p);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0 supplies the constant numerator. */
    register Vec unit asm("vf0");
    /* The squared length and the unit vector are one variable, so the unit vector takes the
       squared length's register (vf2). */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

}

extern "C" {
extern u32 D_00698E48;
extern f32 D_00635488;
extern const char D_007127E8[], D_00712800[], D_00712818[], D_00712838[];
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);
void *func_00165578(void *, s128 *, s128);
f32 func_0036F548(void *, f32, f32);
s32 func_0036F508(void *, s32, s32);
void func_0035AB88(Name *, const char *);
f32 func_00350108();
s32 func_00343800(Body *);
f32 func_0036DBF4(f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168968(f32, f32, f32);
void func_00349B2C(void *, const char *);

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
static inline f32 Random(f32 low, f32 high)
{
    /* matching device: vf0 supplies one. */
    register Vec unit asm("vf0");
    Vec r;
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
#endif

void func_0034AE28(Impact *self, s128 dir, u8 shake, s128 axis)
{
    Handle handle;
    Name name;
    s128 pos = self->position;
    bool special = self->type == 2;
#ifdef VERSION_SCPS_15096
    f32 scale = Random(0.7f, 0.85f);
#else
    f32 scale = func_0036F548(&D_00698E48, 0.7f, 0.85f);
#endif
    if (self->body->flags & 0x80)
        scale += func_00350108() * 0.3f;
    func_0035AB88(&name, D_007127E8);
    s128 size = m2c_ee_vec4_bits(scale, scale, scale, 0);
    func_00165494(&handle, &name.lo, pos, size, dir);
    ((u8 *)func_001652F0(&handle.id))[1] = 1;
    if (special) {
        ((Effect *)func_001652F0(&handle.id))->scale = 0.9f;
    } else if (!func_00343800(self->body)) {
        Body *body = self->body;
        Vec p = (Vec)setY(body->position, body->height);
        Vec delta = __builtin_mips5900_vsub(15, p, (Vec)pos, p);
        Vec normal = normalize(delta);
        Vec dot = sumXYZ(__builtin_mips5900_vmul(15, (Vec)axis, normal, delta));
        f32 angle = getX((s128)dot);
        if (angle > func_0036DBF4(1.04719734f)) {
            Effect *entry = (Effect *)func_001652F0(&handle.id);
            entry->scale = func_0036F548(&D_00698E48, 1.5f, 2.2f);
        }
    }

    func_0035AB88(&name, D_00712800);
    Vec up = (Vec)m2c_ee_vec4_bits(0, 4.0f, 0, 0);
    Vec point = __builtin_mips5900_vadd(15, (Vec)pos, up, up);
    func_00165578(&handle, &name.lo, (s128)point);
    ((u8 *)func_001652F0(&handle.id))[1] = 1;
    if (shake) {
        func_0020C0F8(-0.7f, 3.0f, D_00635488 * 80.0f, 0.0f);
#ifdef VERSION_SCPS_15096
        f32 depth = Random(-5.0f, -20.0f);
        f32 angle = Random(10.0f, 30.0f);
#else
        f32 depth = func_0036F548(&D_00698E48, -5.0f, -20.0f);
        f32 angle = func_0036F548(&D_00698E48, 10.0f, 30.0f);
#endif
        func_00168968(angle * D_00635488, 0.0f, depth);
    }
    if (special)
        func_0020C0F8(-0.4f, 3.0f, 1.0f, 0.0f);
    const char *sound = func_0036F508(&D_00698E48, 0, 100) < 50 ? D_00712818 : D_00712838;
    func_00349B2C(self->body->sound, sound);
    self->vtable[10](self);
}
}
