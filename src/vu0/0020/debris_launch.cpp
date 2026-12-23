#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the launch code, the ray query and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Effect { u8 pad[8]; f32 scale; };
struct Hit { u8 pad[0x2C]; bool hit; u8 pad2D[3]; };
struct Debris {
    Vec position;
    Vec velocity;    /* 0x10 */
    Vec axis;        /* 0x20 */
    u8 pad30[0x10];
    f32 angle;       /* 0x40 */
    f32 spin;        /* 0x44 */
    s32 kind;        /* 0x48 */
    s32 count;       /* 0x4C */
    f32 duration;    /* 0x50 */
    f32 gravity;     /* 0x54 */
    bool active;     /* 0x58 */
};

static inline Vec scale(Vec v, f32 f)
{
    Vec r;
    return __builtin_mips5900_vmulf(15, v, f, r);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec setW(Vec v, f32 w)
{
    s128 hi;
    /* matching device: retain XYZ and replace the W word. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(hi), (s128)v);
}

static inline Vec vertical(f32 y)
{
    f32 zero = 0.0f;
    s128 xy = m2c_ee_ppacw_bits(y, zero);
    s128 zw = m2c_ee_ppacw_bits(zero, zero);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

}

extern "C" {
extern u32 D_00698E48;
extern const char D_006E08B0[]; /* "fx_com_weak_trail" */
f32 func_0036F548(void *, f32, f32);
s32 func_0036F508(void *, s32, s32);
Vec func_00359D08();
void func_0020D244(Vec, Vec, f32, f32);
void Octaword_fromText(Name *, const char *);
void func_00165578(Handle *, const Name *, s128);
void func_0020D07C(Debris *, Handle *, f32);
Effect *func_001652F0(Handle *);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
s32 *func_00238BF8(Vec);
}

static inline f32 random(f32 low, f32 high) { return func_0036F548(&D_00698E48, low, high); }

extern "C" void func_0020C62C(Debris *self, s128 direction, f32 duration, f32 strength)
{
    if (self->active)
        return;

    self->duration = duration;
    self->count = 1;
    f32 gravity = random(0.4f, 0.43f);
    f32 rise = random(110.0f, 140.0f);
    f32 speed = random(90.0f, 120.0f);
    self->axis = func_00359D08();
    self->spin = random(17.453289f, 29.670593f);
    if (func_0036F508(&D_00698E48, 0, 2) > 0)
        self->spin = -self->spin;
    self->angle = 0.0f;

    if (self->kind == 2) {
        gravity += random(-0.2f, 0.3f);
        self->duration += random(0.0f, 0.1f);
        speed = random(-35.0f, 25.0f);
        rise += random(25.0f, 36.0f);
        self->spin *= random(1.25f, 2.0f);
        Vec lift = vertical(random(0.0f, 3.0f));
        self->position = add(self->position, lift);
        func_0020D244(self->position, (Vec)direction, strength, 1.0f);
        Handle handle;
        Name name;
        Octaword_fromText(&name, D_006E08B0);
        func_00165578(&handle, &name, 0);
        func_0020D07C(self, &handle, gravity);
        func_001652F0(&handle)->scale = 1.25f;
    } else {
        Vec drop = vertical(-6.0f);
        Vec below = add(self->position, drop);
        bool bounce = self->kind == 1;
        if (!bounce) {
            Hit hit;
            func_0029023C(&hit, add(self->position, vertical(5.0f)), below, 0, 0, 0);
            if (!hit.hit)
                bounce = true;
        }
        if (bounce) {
            s32 *ground = func_00238BF8(below);
            if (ground && *ground == 1)
                bounce = false;
        }
        if (bounce) {
            self->duration += random(0.03f, 0.08f);
            self->spin *= random(1.1f, 1.3f);
            Vec lift = vertical(random(4.0f, 11.0f));
            self->position = add(self->position, lift);
            speed *= 1.2f;
            rise *= -2.5f;
            gravity += random(-0.05f, -0.3f);
        }
    }

    self->active = true;
    self->gravity = gravity;
    self->velocity = setW(setY(scale((Vec)direction, speed), rise), 0.0f);
}
