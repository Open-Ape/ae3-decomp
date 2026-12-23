/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: names the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 {
    v4sf q;
    Vec4() {}
    Vec4(u128 a) { q = (v4sf)a; }
    Vec4(v4sf a) { q = a; }
};
struct Name { s128 q[2]; };
struct Model {
    u8 pad[0x1D0];
    f32 fade;
};

/* Inferred from the state dispatch, the shot effect and the two model fades. */
struct Boss {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[8], paused, gap79[0x67];
    Model *model;
    u8 gapE4[12];
    Vec4 position;
    u128 facing;
    u8 gap110[0x20];
    Vec4 target;
    Model *other;
    f32 fade;
    u8 gap148[0x338];
    u8 shot[0x540], charge[0x80], burst[4];
};

extern "C" {
extern const char D_006B8428[], D_006B8450[], D_006B9558[], D_006B96D0[];
void func_001043E8(Boss *, s32, u8);
void func_00104470(Boss *, s32);
f32 func_001044B8(Boss *, s32);
f32 func_00106E84(u128, u128);
void func_0010CD14(void *);
void func_0010CD9C(void *);
void func_0010D080(void *, u128);
void func_0010F074(Model *, const char *, const char *);
s32 BulletEntity_006AEAB8_create(Name *, const char *, u128, u128, Boss *);
Name Octaword_fromText(const char *);
u128 func_00359D08();
u128 func_0044BE04(u128);
}

/* matching device: pack the scalar lanes without a memory round trip. */
static inline u128 Pack(f32 x, f32 y, v4si zw)
{
    v4si xy;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 Normalize(u128 a)
{
    v4sf v = (v4sf)a;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return (u128)v;
}

/* matching device: max.s and min.s in the operand order retail uses. */
static inline f32 Max(f32 a, f32 b) { asm("max.s %0,%1,%0" : "+f"(b) : "f"(a)); return b; }
static inline f32 Min(f32 a, f32 b) { asm("min.s %0,%1,%0" : "+f"(b) : "f"(a)); return b; }

static inline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4((u128)__builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, vz)); }
static inline Vec4 operator-(Vec4 a, Vec4 b) { return Vec4((u128)__builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, vz)); }
static inline Vec4 operator*(Vec4 a, f32 f) { return Vec4((u128)__builtin_mips5900_vmulf(15, (v4sf)a.q, f, vz)); }

extern "C" void func_0044B4C8(Boss *p)
{
    s32 state = -1;
    if (!p->paused && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        func_00104470(p, 1);
        func_0010F074(p->model, D_006B8428, D_006B8450);
        func_0010F074(p->other, D_006B8428, D_006B8450);
        func_0010F074(p->model, D_006B8428, D_006B8450);
        func_0010F074(p->other, D_006B8428, D_006B8450);
        func_0010CD14(p->charge);
        break;
    case 1: {
        /* matching device: an unused name fills the 0x20 bytes retail leaves on the stack. */
        Name unused[1];
        /* matching device: both offsets share the zero Z and W pair in t6. */
        register v4si none asm("t6");
        asm("ppacw %0,%1,%2" : "=r"(none) : "r"(0.0f), "r"(0.0f));
        Vec4 muzzle = p->position + Vec4(Pack(0.0f, 20.0f, none));
        Vec4 from = p->position + Vec4(Pack(0.0f, 15.0f, none));
        /* The factor is set before the call, which keeps the target load after the sum. */
        f32 spread = 4.0f;
        Vec4 sum = from + Vec4(func_00359D08()) * spread;
        Vec4 dir = Vec4(func_0044BE04((u128)(p->target - sum).q));
        Vec4 start = muzzle + dir * 10.0f;
        Name name = Octaword_fromText(D_006B9558);
        BulletEntity_006AEAB8_create(&name, D_006B96D0, (u128)start.q, (u128)dir.q, p);
        func_0010D080(p->shot, (u128)(muzzle + dir * 10.0f).q);
        func_0010CD14(p->shot);
        if (func_001044B8(p, 0) > 5.0f) {
            func_0010CD9C(p->charge);
            func_0010CD14(p->burst);
            func_001043E8(p, 3, 1);
        } else {
            p->delay = 0.099999994f;
        }
        break;
    }
    case 2:
        break;
    }
    f32 angle = func_00106E84(p->facing, Normalize((u128)(p->target - p->position).q));
    f32 fade = Min(Max(0.5f - angle, 0.0f), 1.0f);
    p->fade = fade;
    p->model->fade = fade;
    p->other->fade = p->fade;
}
