// Follows a ray through connected triangles. Returns the end point and stores the last triangle in `out`, or returns
// zero when the ray does not start in this triangle.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

union Point {
    s128 q;
    f32 lane[4];
};

struct Triangle {
    u8 pad0[0x40];
    s128 points[3];
};

struct Ray {
    s128 origin, direction;
    s32 crossings;
    f32 distance;
};

extern "C" {
s32 func_0021B3F8(Triangle *);                    // number of neighbours
Triangle *func_0021B404(Triangle *, s32 index);   // neighbour
s32 func_0021B444(Triangle *, s32 index);
s32 func_0021EE00(Ray *, s128 from, s128 to);
s128 func_0021BD3C(Triangle *, s128 point, s128 direction, f32 length, Triangle **out);
}

static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
}

static inline s128 scale(s128 a, f32 s)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vec)a, s, (Vec)a);
}

static inline s64 differs(s128 a, s128 b)
{
    s128 equal = (s128)__builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)equal);
    u64 bits = packed;
    u64 inverse;
    /* matching device: invert the packed mask in one doubleword instruction. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(bits));
    s64 result = 0;
    if (inverse != 0) {
        result = 1;
        bits = 0; /* matching device: a dead store delays the conversion of this branch into a compare. */
    }
    return result;
}

/* matching device: a one-byte struct keeps the result a byte until the caller tests it. */
struct Flag {
    bool set;
};

static inline Flag crossesEdges(Triangle *self, Ray *ray)
{
    Flag flag;
    flag.set = false;
    /* matching device: the union read keeps the first corner load after the stores to the ray. */
    if (func_0021EE00(ray, ((Point *)&self->points[0])->q, self->points[1])
        && func_0021EE00(ray, self->points[1], self->points[2])
        && func_0021EE00(ray, self->points[2], self->points[0]))
        flag.set = true;
    return flag;
}

extern "C" s128 func_0021BD3C(Triangle *self, s128 point, s128 direction, f32 length, Triangle **out)
{
    Ray ray;
    ray.origin = point;
    ray.direction = direction;
    ray.crossings = 0;
    ray.distance = length;
    bool inside = crossesEdges(self, &ray).set;
    if (inside) {
        s128 end = add(point, scale(direction, ray.distance));
        f32 rest = length - ray.distance;
        if (out)
            *out = self;
        if (rest > 0.0f) {
            for (s32 i = 0; i < func_0021B3F8(self); i++) {
                if (!func_0021B444(self, i)) {
                    s128 result = func_0021BD3C(func_0021B404(self, i), end, direction, rest, out);
                    if (differs(result, 0))
                        return result;
                }
            }
        }
        return end;
    }
    return 0;
}
