#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    s128 lo, hi;
};
struct Handle {
    s16 id, generation;
};

/* Inferred from the motion below and the transform built by func_0020CAB0. */
struct Debris {
    s128 position;
    v4sf velocity;
    v4sf axis, pivot;
    f32 angle, spin;
    s32 unk48;
    s32 state;
    f32 delay, life;
};

struct Hit {
    s128 position, normal;
    s32 unk20, unk24, surface;
    bool found;
};
struct Surface {
    u8 pad[0x80];
    Name effect;
};

extern "C" {
extern f32 D_00635488;
extern s32 D_00635480;
extern u8 D_00698E48[];
extern const Name D_006E0940;
v4sf func_00359D08();
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
Surface *func_002907FC(s32);
void *func_00165494(Handle *, const Name *, s128, v4sf, s128);
void func_00237E84(s128, Surface *, s32, const char *);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
void func_0020C0F8(f32, f32, f32, f32);
f32 func_0036F548(void *, f32, f32);
void func_0020CCB0(Debris *);
}

static inline v4sf makeVec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pair the float words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf add(v4sf a, v4sf b)
{
    v4sf r;
    return __builtin_mips5900_vadd(15, a, b, r);
}

static inline v4sf scale(v4sf v, f32 k)
{
    v4sf r;
    return __builtin_mips5900_vmulf(15, v, k, r);
}

static inline s128 scaleBits(s128 bits, f32 k)
{
    v4sf v = (v4sf)bits;
    return (s128)__builtin_mips5900_vmulf(15, v, k, v);
}

static inline f32 dot(v4sf a, v4sf b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 r;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(r) : "r"(d));
    return r;
}

static inline f32 truncate(f32 x)
{
    f32 r;
    /* matching device: truncate entirely in floating point registers. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 remainder(f32 x, f32 y) { return x - truncate(x / y) * y; }

static inline f32 wrapAngle(f32 a)
{
    if (a < 0.0f)
        return remainder(a - 3.1415927f, 6.2831855f) + 3.1415927f;
    return remainder(a + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline s128 subtractBits(s128 a, s128 b)
{
    v4sf r;
    r = __builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, r);
    return (s128)r;
}

static inline s128 addBits(s128 a, s128 b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, r);
    return (s128)r;
}

/* Moves one piece of debris: a random drift first, then a fall with bounces until its life runs out. */
void func_0020CCB0(Debris *self)
{
    f32 dt = D_00635488;
    if (self->state == 1) {
        self->delay -= dt;
        if (self->delay > 0.0f) {
            v4sf drift = scale(scale(func_00359D08(), 30.0f), dt);
            self->position = addBits(self->position, (s128)drift);
        } else {
            self->state = 2;
        }
    }
    if (self->state != 2)
        return;

    s128 step = scaleBits((s128)self->velocity, dt);
#ifndef VERSION_SCPS_15096
    s128 bounce = step;
#endif
    self->position = addBits(self->position, step);
    Hit hit;
    func_0029023C(&hit, subtractBits(self->position, step), self->position, 0, 0, 0);
    if (hit.found) {
        if (__builtin_sqrtf(dot(self->velocity, self->velocity)) >= 60.0f) {
            self->position = hit.position;
            Surface *surface = func_002907FC(hit.surface);
            if (*(s8 *)&surface->effect) {
                Handle effect;
                Name name = surface->effect;
                func_00165494(&effect, &name, hit.position, makeVec(1.0f, 1.0f, 1.0f, 0.0f), hit.normal);
                func_00237E84(self->position, surface, 0, "Shock");
                Name sound;
                const Name *key = &sound;
                sound = D_006E0940;
                func_0036252C(key, self->position, 64, 64, 0, 0, 0, 1.0f);
            }
            func_0020C0F8(-0.2f, 2.0f, 0.4f, 0.0f);
        }
#ifndef VERSION_SCPS_15096
        if (D_00635480 == 1)
            bounce = scaleBits(step, 0.792459011f);
#endif
        v4sf normal = (v4sf)hit.normal;
#ifdef VERSION_SCPS_15096
        self->velocity = add(scale(self->velocity, 0.7f), scale(scale(normal, dot((v4sf)step, normal)), -80.0f));
#else
        self->velocity = add(scale(self->velocity, 0.7f), scale(scale(normal, dot((v4sf)bounce, normal)), -80.0f));
#endif
        self->life += func_0036F548(D_00698E48, 0.1f, 0.2f);
    }
    self->velocity = scale(self->velocity, 0.97f);
    self->velocity = add(self->velocity, makeVec(0.0f, -6.0f, 0.0f, 0.0f));
    f32 spin = self->spin;
    f32 *angle = &self->angle;
    f32 turned = wrapAngle(*angle + spin * dt);
    f32 left = self->life - dt;
    *angle = turned;
    self->life = left;
    self->spin = spin * 0.98f;
    if (left <= 0.0f)
        self->state = 4;
}
