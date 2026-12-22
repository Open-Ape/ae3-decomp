#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Mesh;
struct Walker;
struct Listener {
    virtual void blocked(Walker *, const u128 *, s32);
};

/* Layout shared with the edge plane setup in func_00186E5C. */
struct Walker {
    u128 position;
    Mesh *mesh;
    u8 pad14[12];
    u128 planes[3];
    s32 neighbour[3];
    bool blocked;
    Listener *listener;
};

extern "C" {
f32 func_0049E974(u128);
/* matching device: the point is passed as one 128-bit value; only the low byte of the result is used. */
s32 func_0021B788(Mesh *, u128, f32);
/* matching device: the last argument is the address of the retry flag; the definition names it as an integer. */
u128 func_0021BEA8(Mesh *, u128, u128, Mesh **, bool *);
Vec func_00359D80();
void func_00186E5C(Walker *);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: read the low word of the packed value. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec Sum3(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 Dot(Vec a, Vec b)
{
    return GetX(Sum3(__builtin_mips5900_vmul(15, a, b, a)));
}

static inline f32 Root(f32 x)
{
    f32 r;
    /* matching device: the retail helper keeps two delay slots before the square root. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline u128 SetY(u128 v, f32 y)
{
    Words low;
    /* matching device: replace Y while keeping X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"((Words)v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)low);
}

static inline f32 GetY(u128 v)
{
    return GetX((Vec)__builtin_mips5900_prot3w((Words)v));
}

extern "C" u128 func_00186FBC(Walker *self, const u128 *target, bool commit)
{
    if (!self->mesh)
        return *target;
    f32 best = 0.0f;
    s32 edge = -1;
    for (s32 i = 0; i < 3; ++i) {
        if (self->neighbour[i] < 0) {
            u128 plane = self->planes[i];
            f32 distance = Dot((Vec)plane, (Vec)*target) + func_0049E974(plane);
            if (distance < best) {
                best = distance;
                edge = i;
            }
        }
    }
    if (edge < 0) {
        self->blocked = false;
    } else {
        if (!self->blocked) {
            if (self->listener)
                self->listener->blocked(self, target, edge);
            self->blocked = true;
        }
    }

    u128 end = SetY(*target, 0.0f);
    u128 result = end;
    if (func_0021B788(self->mesh, end, 0.0f) & 0xFF) {
        self->position = *target;
        return *target;
    }
    Vec delta;
    delta = __builtin_mips5900_vsub(15, (Vec)end, (Vec)self->position, delta);
    delta = (Vec)SetY((u128)delta, 0.0f);
    f32 radius = Root(Dot(delta, delta)) * 0.5f;
    f32 zero;
    Mesh *hit = 0;
    for (s32 i = 0; i < 100; ++i) {
        bool retry;
        zero = 0.0f;
        hit = 0;
        retry = false;
        result = func_0021BEA8(self->mesh, SetY(self->position, zero), result, &hit, &retry);
        if (!retry)
            break;
        Vec step = func_00359D80();
        f32 reach = radius;
        radius *= 1.01f;
        step = __builtin_mips5900_vmulf(15, step, reach, step);
        result = (u128)__builtin_mips5900_vadd(15, (Vec)end, step, step);
    }
    if (!hit || !(func_0021B788(hit, result, zero) & 0xFF))
        return self->position;
    result = SetY(result, GetY(*target));
    if (commit) {
        self->position = result;
        self->mesh = hit;
        func_00186E5C(self);
    }
    return result;
}
