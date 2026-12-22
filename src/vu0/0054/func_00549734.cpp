#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { Vec x, y, z, pos; };

/* Inferred from the shared setters called on self + 0x60. */
struct Body {
    s128 pos, dir;
    u8 pad20[0x1D0];
    s64 attacker;
    u8 pad1F8[0x3C];
    f32 flash, stun;
    u8 pad23C[0x40];
    s32 health;
    s32 flags;
    s32 options;
    s32 state;
    u8 pad28C[0x14];
    u8 shake[0x10];
};
struct Obj {
    u8 pad0[0x60];
    Body body;
};
struct Hit {
    u8 pad0[0x10];
    s128 point;
    f32 power;
    u8 pad24[0x1C];
    s64 attacker;
    s64 id() const { return attacker; }
};

extern "C" {
extern u8 D_00740DA0[];
void func_00441F40(Matrix *);
s32 func_002BFE18(void *);
void func_002464B0(void *, void *, f32, f32);
s128 func_0044BE04(s128);
s128 func_0044C3C8(s128, f32);
void func_00359F44(Matrix *, const Matrix *);
void func_002CA28C(Body *, s128, f32);
}

/* matching device: use the VU accumulator for XYZ and clear W separately. */
static inline Vec Cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    Vec z = unit;
    return __builtin_mips5900_vmulbc(8, z, z, 1, v);
}

static inline Vec UnitY()
{
    /* matching device: reserve a VU destination for the two masked writes. */
    Vec v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.pos, v, 8, t);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" s32 func_00549734(Obj *self, void *source, void *, Hit *hit)
{
    Matrix m;
    func_00441F40(&m);
    Body *body = &self->body;
    if (!(self->body.flags & 0x20000000) || self->body.attacker == hit->id() || self->body.stun > 0.0f)
        return 0;
    if ((bool)(self->body.options & 1) && !func_002BFE18(source))
        return 0;
    body->attacker = hit->attacker;
    func_002464B0(body->shake, D_00740DA0, 1.0f, 1.0f);
    body->health -= (s32)hit->power;
    if (!(body->flags & 0x40000000) && body->health < 0) {
        body->state = 0x23;
        body->flags |= 0x40000000;
    }
    s128 point = setW(hit->point, 1.0f);
    m.z = (Vec)func_0044BE04(self->body.dir);
    Vec side = Cross(UnitY(), m.z);
    s128 x = func_0044BE04((s128)side);
    m.x = (Vec)x;
    m.y = Cross(m.z, (Vec)x);
    m.pos = (Vec)func_0044C3C8(self->body.pos, 1.0f);
    func_00359F44(&m, &m);
    Vec local = transform(m, (Vec)point);
    func_002CA28C(body, (s128)local, hit->power * 0.14999999f);
    body->flash = 2.0f;
    if (hit->power > 15.0f)
        body->stun = 1.0f;
    return 1;
}
