/* matching device: the folder enables the VU0 vector registers; -fno-gcse keeps both copies of the flat offset. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 least(f32 a, f32 b)
{
    f32 r;
    /* matching device: the compiler would fold the minimum of two constants. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 getY(u128 v)
{
    Words lane = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: take the low word of the rotated vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(lane));
    return y;
}

static inline Vec squaredLength(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return d;
}

static inline f32 length(Vec v)
{
    f32 square;
    /* matching device: take the low word of the squared length. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(squaredLength(v)));
    return __builtin_sqrtf(square);
}

static inline Vec divideByRoot(Vec v, Vec square)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, square, 1));
    return __builtin_mips5900_vmulf(15, v, inv, square);
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Body {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
};

struct Owner {
    u8 pad0[4];
    Body *body;
};

struct Blend {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 unkC;
    f32 value, start, end;
};

struct Follower {
    u8 pad0[0x64];
    Owner *owner;
    u8 pad68[8];
    u8 mover[0x10];
    u128 position;
    u8 pad90[0x20];
    f32 riseSpeed, riseTarget;
    u8 padB8[4];
    f32 height, heightStart, heightTarget;
    u8 padC8[0xF8];
    Blend blend;
    u8 pad1DC[0x1F0];
    bool catchingUp;
};

extern "C" {
u128 Vector_withHeight(u128, f32);
f32 easeLinear(f32);
void Mover_steerTo(void *, u128, f32, f32);

static inline u128 worldPosition(Follower *self)
{
    f32 height = self->height;
    return Vector_withHeight(self->position, height);
}

/* Pulls the follower to within 80 units of the actor once it has fallen farther behind. */
void genieEntity_keepNear(Follower *self)
{
    void *mover = self->mover;
    f32 zero = 0.0f;
    self->catchingUp = false;
    Body *body = self->owner->body;
    u128 target = setY(body->position, body->height);
    u128 current = worldPosition(self);
    Vec offset = sub((Vec)target, (Vec)current);
    u128 flat = setY((u128)offset, zero);
    f32 limit = 80.0f;
    Vec step = (Vec)flat;
    if (length((Vec)flat) > limit) {
        /* matching device: keep the squared length in vf2 and normalize in place. */
        register Vec dir asm("vf2") = squaredLength(step);
        asm("" : "+j"(dir));
        dir = divideByRoot(step, dir);
        step = __builtin_mips5900_vmulf(15, dir, limit, step);
        Vec near = sub((Vec)target, step);
        u128 goal = (u128)near;
        f32 rate = 0.2f;
        f32 height = getY(worldPosition(self));
        Mover_steerTo(mover, goal, 0.9f, rate);
        self->catchingUp = true;
        self->blend.start = self->blend.value;
        self->height = height;
        self->heightTarget = height;
        self->riseTarget = zero;
        self->blend.end = 0.698131621f;
        self->riseSpeed = zero;
        self->blend.duration = rate;
        self->blend.time = least(zero, rate);
        self->blend.curve = easeLinear;
        self->heightStart = height;
    }
}
}
