/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4 withW(f32 w) const
    {
        Words t;
        /* matching device: replace the last lane with a packed word interleave. */
        asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(q));
        t = __builtin_mips5900_prot3w(t);
        return Vec4((u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)q));
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

struct Quad {
    u128 q;
    Quad(const Vec4 &v) { q = v.q; }
};

/* Layouts inferred from the field accesses. Names are guesses. */
struct Params {
    u8 pad[0x100];
    f32 damping, divisor;
};
struct Self {
    Vec4 velocity, step;
    bool initialized;
    f32 timer, elapsed;
    Params *params;
    Vec4 position;
    u8 pad40[0x60];
    Vec4 target;
};

extern "C" {
void func_0037A738(f32 *, f32);
void func_0037A6DC(f32 *, f32);
/* matching device: quadwords where the matched definition of this callee takes float vectors; same registers. */
f32 func_004748AC(u128, u128);
}

static inline f32 length(const Vec4 &v) { return __builtin_sqrtf(func_004748AC(v.q, v.q)); }

extern "C" void func_0060D114(Self *self)
{
    if (!self->initialized) {
        self->position = self->target;
        self->initialized = true;
    }
    func_0037A738(&self->timer, 1.0f);
    f32 elapsed = self->elapsed;
    f32 divisor = self->params->divisor;
    for (s32 i = 0; i < 5; ++i) {
        Vec4 d = self->target - self->position;
        f32 len = length(d);
        elapsed += 0.0033333327f;
        Vec4 step = d * (1.0f / len) * (len / divisor);
        self->step = step;
        Vec4 velocity = self->velocity + step;
        self->velocity = velocity;
        Vec4 position = self->position + velocity;
        /* matching device: a second record type for the damped velocity. The game stores the velocity twice per step;
           with one type the compiler drops the first store. The original types are not known. */
        *(Quad *)&self->velocity = Quad(velocity * self->params->damping);
        self->position = position.withW(1.0f);
    }
    f32 result;
    func_0037A6DC(&result, elapsed);
    self->elapsed = result;
}
